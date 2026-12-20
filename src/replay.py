#!/usr/bin/env python3
"""Render original frame numbers on Apple silicon. No remote access or Python packages required."""
from pathlib import Path
import subprocess as sp
import argparse, json, os, shutil, hashlib, tempfile

ROOT = Path(__file__).resolve().parent.parent
PLAN = json.loads((ROOT / 'src/finish/plan.json').read_text())
OUT = ROOT / 'test/replay'
PASSES={'color':0,'wire':3,'clay':4,'normals':5,'depth':6}
SAMPLES = (208,192,184,128,160,176,192,192,192,192,192,192)

def configuration(key,quality):
    n,sm,steps = SAMPLES[key],6656,80
    if key in (0,3):
        sm,steps = 6144,72
    return {'draft':(960,402,4,1536,18,768),
            'look':(1920,804,32,3456,40,1536),
            'master':(3840,1608,n,sm,steps,2048),
            'still':(7680,3216,384,8192,112,2048)}[quality]

def shot_for(target):
    for s in PLAN['shots']:
        if target.isdecimal() and 0<=int(target)-s['start']<s['length']:
            return s,int(target)
        if s['shot']==target.upper():
            return s,s['start']+s['length']//2
    raise ValueError('请输入镜号 A01 至 L08 或 0 到 11519 之间的帧号')

def prepare(reel,live):
    src = ROOT / ('src/render' if live else 'production/reels/'+reel)
    if not (src/'main.mm').is_file():
        raise FileNotFoundError(src/'main.mm')
    compiler=ROOT/'src/render/compile.sh'
    base=ROOT/'cache/replay'/('live' if live else reel)
    work=base/'src/render'
    work.mkdir(parents=True,exist_ok=True)
    # The compiler creates its cache directory if no link exists yet.
    maps=ROOT/'cache/replay/maps'
    maps.mkdir(exist_ok=True)
    if not (base/'cache').exists():
        (base/'cache').symlink_to(maps,target_is_directory=True)
    # Rebuild from a private copy, leaving the production source untouched.
    sources=sorted([f for f in src.iterdir() if f.suffix in ('.h','.mm','.metal')]+[compiler])
    sha=hashlib.sha256()
    for f in sources:
        sha.update(f.name.encode())
        sha.update(f.read_bytes())
    sig=base/'source.sha256'
    exe=base/'bin/yideng'
    if not exe.exists() or not sig.is_file() or sig.read_text()!=sha.hexdigest():
        for f in sources:
            shutil.copy2(f,work/f.name)
        sp.run(['/bin/zsh',str(work/'compile.sh')],cwd=base,check=True)
        sig.write_text(sha.hexdigest())
    if not (base/'assets').exists():
        (base/'assets').symlink_to(ROOT/'assets',target_is_directory=True)
    return base,exe

def sink():
    src=ROOT/'src/finish/still_output.mm'
    exe=ROOT/'bin/still_output'
    exe.parent.mkdir(exist_ok=True)
    if not exe.is_file() or src.stat().st_mtime>exe.stat().st_mtime:
        sp.run(['clang++','-std=c++20','-fobjc-arc','-O2','-framework','Foundation','-framework','CoreGraphics','-framework','ImageIO',str(src),'-o',str(exe)],check=True)
    return exe

def movie_sink(dest,w,h):
    local=ROOT/'bin/ffmpeg'
    ff=shutil.which('ffmpeg') or (local if local.is_file() else None)
    if not ff:
        raise SystemExit('MOV 输出需要 FFmpeg。单帧 PNG 只需 macOS 和命令行开发工具。')
    cmd=[ff,'-hide_banner','-loglevel','warning','-nostdin','-y','-filter_threads','4','-f','rawvideo',
         '-pix_fmt','rgba64le','-s',f'{w}x{h}','-framerate','24','-i','pipe:0']
    convert='scale=out_color_matrix=bt709:in_range=full:out_range=tv:flags=lanczos+accurate_rnd+full_chroma_int,format='
    enc=sp.check_output([ff,'-hide_banner','-encoders'],stderr=sp.DEVNULL)
    if b'prores_videotoolbox' in enc:
        cmd+=['-vf',convert+'p210le,setparams=range=tv:color_primaries=bt709:color_trc=bt709:colorspace=bt709','-c:v','prores_videotoolbox','-profile:v','hq']
    else:
        cmd+=['-vf',convert+'yuv422p10le,setparams=range=tv:color_primaries=bt709:color_trc=bt709:colorspace=bt709','-c:v','prores_ks','-profile:v','3']
    return cmd+['-tag:v','apch','-color_range','tv','-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709','-an',dest]

def render(a):
    s,start=shot_for(a.target)
    if a.sequence:
        start,count=s['start'],s['length']
    else:
        count=a.count
    number=start//960
    if count<1 or (start+count-1)//960!=number:
        raise SystemExit('每次调用仅处理一章中的连续帧。请检查起点与帧数。')
    if (start+count)>11520:
        raise SystemExit('超出成片长度')
    if a.quality=='still' and count>1:
        raise SystemExit('8K 短快门模式仅用于单幅剧照。')
    reel=PLAN['reels'][number]
    w,h,n,sm,vol,tex=configuration(number,a.quality)
    flavor='current' if a.live else reel
    name=f"{s['shot']}_{start:05d}_{flavor}_{a.quality}_{a.mode}"
    default=name+('.png' if count==1 else f'_{count}f.mov')
    dst=(a.output or OUT/default).resolve()
    if dst.suffix.lower()!=('.png' if count==1 else '.mov'):
        raise SystemExit('单帧使用 .png，连续帧使用 .mov。')
    dst.parent.mkdir(exist_ok=True,parents=True)
    if dst.exists() and not a.replace:
        raise FileExistsError(f'{dst} 已存在。可用 --replace 重新输出。')
    tmp=dst.with_stem(dst.stem+f'.{os.getpid()}.work')
    print(s['shot'],s['name'],f'{start:05d}–{start+count-1:05d}',flavor,f'{w} × {h}',n,'samples',flush=True)
    base,exe=prepare(reel,a.live)
    mode=PASSES[a.mode]
    cmd=[exe,'-w',w,'-h',h,'-n',n,'-sm',sm,'-tex',tex,'-vol',vol,'-f',start,'-count',count,'-raw',16,'-mode',mode]
    if mode:
        # The Metal source is linked at launch time. Only the copied fragment and
        # post shaders change. The C++ binary and original camera path are retained.
        from workshop.prep import install_passes
        session=tempfile.TemporaryDirectory(prefix='inspect-',dir=base.parent)
        private=Path(session.name)
        tree=private/'src/render';tree.mkdir(parents=True)
        for file in ['common.h','core.metal','river.metal','grade.metal']:
            shutil.copyfile(base/'src/render'/file,tree/file)
        for item in ['assets','cache']:
            (private/item).symlink_to((base/item).resolve(),target_is_directory=True)
        install_passes(tree)
        base=private
        cmd+=['-iris','0','-dof','0','-shutter','.138']
    elif a.quality=='still':
        cmd+=['-shutter','.09375']
    consumer=[sink(),str(w),str(h),tmp] if count==1 else movie_sink(tmp,w,h)
    with sp.Popen(list(map(str,cmd)),cwd=base,stdout=sp.PIPE) as source:
        with sp.Popen(consumer,stdin=source.stdout) as writer:
            source.stdout.close()
            wrc=writer.wait()
        src=source.wait()
    if src or wrc or not tmp.is_file() or tmp.stat().st_size<100:
        raise RuntimeError((src,wrc,'检查渲染与编码日志'))
    tmp.replace(dst)
    print(dst)

if __name__=='__main__':
    p=argparse.ArgumentParser(description='《一灯归》三维镜头重渲，单帧输出 16 位 PNG，连续镜头输出无声 ProRes HQ')
    p.add_argument('target',help='镜号取中帧，如 K03，或指定帧号，如 9915')
    p.add_argument('--quality',choices=['draft','look','master','still'],default='draft')
    p.add_argument('--mode',choices=list(PASSES),default='color')
    x=p.add_mutually_exclusive_group()
    x.add_argument('--sequence',action='store_true',help='输出本镜的完整片段')
    x.add_argument('--count',type=int,default=1,help='从指定帧起输出的帧数')
    p.add_argument('--output',type=Path)
    p.add_argument('--live',action='store_true',help='使用 src/render 工作副本')
    p.add_argument('--replace',action='store_true')
    render(p.parse_args())
