"""Generate the local release ledger only after all decoders and transfer records agree."""
from registry import *
from soundcheck import CLIPS,D,E,MIX,SR
import soundfile as sf
import subprocess as sp
from datetime import datetime,timezone,timedelta

KEYS=['4K','HD','HQ','60s','Share','Vertical','Phone','BTS','Circle','CircleHD','Ears']
LONG=['4K','HQ','HD','Ears']
MEASURED=['4K','HD','Vertical','Phone','Circle','CircleHD']
NAMES=['4K 正片','高清正片','ProRes 422 HQ 母版','4K 预告','预告分享版','4K 动态海报','手机动态海报','三维镜头分解','《两界同天》4K','《两界同天》高清','4K 耳机版']
def load(p):
    return json.loads(Path(p).read_text())
def units(n):
    return ('%.2f GB'%(n/1e9)) if n>=1e9 else ('%.1f MB'%(n/1e6))
def file(k):
    return D/('中元·一灯归-'+CLIPS[k][0])
def summarize(k,title):
    p=file(k)
    assert p.is_file()
    info=dict(id=k,title=title,file=p.name,bytes=p.stat().st_size,sha256=digest(p))
    probe=load(E/('Yideng_'+k+'.probe.json'))
    assert (E/('Yideng_'+k+'.sha256')).read_text().split()[0]==info['sha256']
    assert info['bytes']==int(probe['format']['size'])
    v=next(st for st in probe['streams'] if st['codec_type']=='video')
    info['codec']=v['codec_name']
    info['pixel_format']=v['pix_fmt']
    info['size']=[v['width'],v['height']]
    info['frames']=int(v['nb_frames'])
    info['fps']=v['avg_frame_rate']
    info['bitrate']=int(v['bit_rate'])
    info['audio_layouts']=[s.get('channel_layout','') for s in probe['streams'] if s['codec_type']=='audio']
    info['audio_codec']=next(s['codec_name'] for s in probe['streams'] if s['codec_type']=='audio')
    if k in LONG:
        names=[c['tags']['title'] for c in probe['chapters']]
        assert len(names)==12 and all(n.endswith(q) for n,q in zip(names,PLAN['chapters']))
        info['chapters']=names
    assert info['frames']==24*CLIPS[k][1] and info['fps']=='24/1'
    assert tuple(v[prop] for prop in ('color_range','color_space','color_primaries','color_transfer'))==('tv','bt709','bt709','bt709')
    assert v['duration']==f'{CLIPS[k][1]:.6f}'
    assert all(st['sample_rate']=='48000' for st in probe['streams'] if st['codec_type']=='audio')
    info['audio']=[]
    for a in load(E/(k+'.audio.json')):
        stats=a['match']
        assert a['frames']==CLIPS[k][1]*SR
        offsets=[v[1] for v in stats['offsets']]
        info['audio'].append(dict(channels=a['channels'],loudness=a['levels']['LUFS'],dBTP=max(a['levels']['peak']),
            samples=a['frames'],padding=a['extra'],min_correlation=min(stats['correlation']),windows=len(offsets),
            max_sample_lag=max(map(abs,offsets)),pcm_differences=stats['pcm_changed']))
    assert len(info['audio'])==len(info['audio_layouts'])
    if k in LONG or k in ['60s','Share']:
        checks=(E/(k+'.conform.log')).read_text()
        assert 'VERIFIED '+p.name in checks
        msg=re.search(r'mean abs luma difference (\S+) 99.9% (\S+) max (\S+)',checks)
        info['luma_conform']=[float(z)for z in msg.groups()]
        info['repeat_flags']=int(re.search(r'ambiguous/repeated (\d+)',checks)[1])
    if k in ('Circle','Ears'):
        assert info['codec']=='hevc' and info['pixel_format']=='yuv420p10le'
        assert info['audio_codec']=='pcm_s24le' and info['audio'][0]['pcm_differences']==0
    if k in MEASURED or k in ('HQ','Ears'):
        info['compare']=load(E/('Yideng_'+k+'.quality.json'))
        assert info['compare']['frames']==info['frames']
    print(k,info['bytes'],info['sha256'][:12],flush=True)
    return info
def write_report(ledger):
    capture=load(A/'capture.json')
    records=capture['reels']
    duration=sum(x['wall_seconds'] for x in records)
    samples=sum(x['samples']*x['count'] for x in records)
    table={row['id']:row for row in ledger}
    master=table['HQ']
    assert master['compare']['discrepancies']==0
    assert all(x['pcm_differences']==0 for x in master['audio'])
    replay=load(E/'remix.json')+load(E/'remix-shorts.json')+load(E/'remix-ears.json')
    assert len(set(x['title'] for x in replay))==len(replay)==9
    headphone=load(A/'headphones.json')
    assert table['Ears']['compare']['discrepancies']==0
    assert table['Ears']['compare']['source_wav']==headphone['sha256']==replay[-1]['source']
    assert headphone['dry_checks']==12
    cinema=load(A/'dcp/scope-report.json')
    color=load(A/'dcp/scope-color.json')
    assert cinema['frames']==color['frames']==11520 and not color['suspect']
    assert cinema['reference_audio_sha256']==load(A/'dcp/origin.json')['0:a:1']
    for row in replay:
        assert row['source']==row['regenerated']==digest(D/'原声'/row['title'])
        assert row['changed']==row['max_step']==0
    (A/'remix.json').write_text(json.dumps(replay,indent=2,ensure_ascii=False))
    total_samples=sum(x['samples'] for x in replay)
    q=['# 《中元 · 一灯归》交付核对','',
        '成片以 24 帧每秒播放，时长 480 秒。第一帧编号为 0，最后一帧为 11519。十二段各有 960 帧，合计 121 个镜头。以下 MOV 和 MP4 均采用 SDR、Rec.709 和电视范围编码，影院放映包另计。',
        '', '## 画面制作','',
        f'12 段正片均由 Mac Studio 的 Apple M3 Ultra 渲染。实际日志中，正片分卷累计渲染用时 {duration/3600:.2f} 小时，包含 {samples:,} 次快门子帧采样。这个时间只统计最终分卷的渲染循环。试拍、编译、转码、额外宣传片和海报另计。各章采样数与耗时见[渲染记录](渲染记录.csv)。',
        '', '由分卷直接合并 ProRes 422 HQ 图像，统一标记 Rec.709。给原始分卷和最终 MOV 应用同样的色彩标签后，按显示顺序逐帧读取编码数据并比较 SHA-256。11,520 帧的长度、时间戳和内容均一致。立体声、5.1 的 24 位 PCM 与原始 WAV 逐采样一致。',
        '', '## 放映版本','',
        '| 文件 | 画面 | 格式 | 帧数 | 声道 | 文件大小 |','|---|---|---|---:|---|---:|']
    for v in ledger:
        pix=' × '.join(map(str,v['size']))
        channels='，'.join('立体声' if a['channels']==2 else '5.1' for a in v['audio'])
        codec=dict(h264='H.264',hevc='HEVC 10 位',prores='ProRes 422 HQ')[v['codec']]
        q.append(f"| [{v['title']}](../film/{v['file']}) | {pix} | {codec} | {v['frames']} | {channels} | {units(v['bytes'])} |")
    q+=['','## 压缩检查','',
        '正片、竖屏动态海报和《两界同天》分别与各自的 ProRes 母版逐帧比对。测量涵盖每个版本的全部画面，比较高清版时先将参考画面缩至相同分辨率。结果反映压缩前后保真度，未对艺术质量评分。','',
        '| 版本 | 视频平均码率 | PSNR | 平均 SSIM | VMAF 模型 | 平均 VMAF |','|---|---:|---:|---:|---|---:|']
    for k in MEASURED:
        c=table[k];x=c['compare']
        q.append(f"| {c['title']} | {c['bitrate']/1e6:.2f} Mbps | {x['PSNR']:.2f} dB | {x['SSIM']['mean']:.5f} | {x['model']} | {x['VMAF']['mean']:.3f} |")
    motion={k:load(E/(k+'-motion.json')) for k in ('portrait','circle')}
    for k,n in zip(('portrait','circle'),(360,480)):
        assert motion[k]['frames']==n and not motion[k]['moved']
    (A/'motion.json').write_text(json.dumps(motion,indent=2))
    before,join,after=motion['circle']['hi']['join']
    q+=['','## 两支连续镜头','',
        '竖屏动态海报 360 帧，横屏《两界同天》480 帧。分别解码两个尺寸后，比较缩小的亮度图及相邻帧，未发现两版之间的错帧或连续重复帧。',
        '',f'《两界同天》4K 的最后一帧接回第一帧时，亮度平均绝对变化为 {join:.3f} 级（满量程 255）。接点前一步为 {before:.3f}，后一步为 {after:.3f}。首尾在三维相机路径及动作上闭合，未重复首帧。4K MOV 内的 24 位双声道 PCM 与独立 WAV 逐采样一致。播放器重新载入文件时仍可能短暂停顿。[连续镜头数据](../production/motion.json)',
        '','## 声音核对','',
        '所有音轨均为 48 kHz。正片每声道 23,040,000 个采样点，每帧 2,000 个。解出各版音频后，用原始 WAV 逐声道对照，并在有足够信号的每两秒窗口检查时间偏移。峰值用 4 倍过采样测量。','',
        '| 版本 | 声道 | 综合响度 | 真峰值 | 核对窗口数 | 最大偏移（采样点） |','|---|---|---:|---:|---:|---:|']
    for v in ledger:
        for t in v['audio']:
            q.append(f"| {v['title']} | {'立体声' if t['channels']==2 else '5.1'} | {t['loudness']:.2f} LUFS | {t['dBTP']:.2f} dBTP | {t['windows']} | {t['max_sample_lag']} |")
    q+=['', f'在空工作目录中，从乐谱、单音采样与音效程序重建了整部电影的配乐、环境与动作音效、立体声、5.1 及耳机混音，以及四支短片的配乐或混音。九份 24 位 WAV 合计 {total_samples:,} 个采样值，逐个比较均相同，文件 SHA-256 也与发行版一致。[重建记录](../production/remix.json)保留了每份文件的核对结果。',
        '',f"耳机版从 {headphone['total']:,} 个原始音效事件出发。{headphone['paths']:,} 个定位在不同方向或声场里，低频底音单独保留。封装时核对全部 11,520 帧 HEVC 编码数据、时间戳和解码配置，与普通 4K 版逐项一致。双声道 24 位 PCM 和耳机版 WAV 逐采样相同。[耳机版制作记录](../production/headphones.json)",
        '', '## 影院版','',
        f"Mac Studio 上的 [4K Scope 放映包](影院放映.md) 采用 12 位 XYZ。逐帧解码后，以 160 × 67 的 RGB 缩略图比较逆转换结果和母版，平均绝对差为 {color['average']:.3f} 级，满量程为 255。六声道 PCM 与电影 5.1 混音一致。已做软件检查，尚未在实体影厅试放。",
        '','## 可复查资料','',
        '四版正片与两个横版预告均使用独立审片文件复核顺序。正片按 121 镜剪辑表逐帧匹配，预告按 43 镜重剪表匹配并保留首尾淡入淡出。详情见[声画同步表](声画同步表.csv)、[预告剪辑表](预告剪辑表.csv)和[源工程说明](源工程.md)。',
        '', '放映册、视频、原声、海报、剧照、剪辑时间线和三维道具的 SHA-256 收在 [film/文件校验.sha256](../film/文件校验.sha256)。在 film 文件夹内运行 `shasum -a 256 -c 文件校验.sha256` 可以核对本机副本。制作样片单独留存。','']
    (R/'doc/交付核对.md').write_text('\n'.join(q))
def publish():
    movie_records=[summarize(k,n) for k,n in zip(KEYS,NAMES)]
    (A/'release.json').write_text(json.dumps(movie_records,indent=1,ensure_ascii=False))
    write_report(movie_records)
    catalog=load(A/'stills.json')
    assert len(catalog)==26
    assert (D/'一灯归 · 放映册.html').is_file()
    assert (D/'剧照/00-剧照索引.jpg').is_file()
    for ref in ('三维道具/一灯归-朱砂鹤与莲灯.usdz','三维道具/一灯归-朱砂鹤与莲灯.glb','三维道具/一灯归 · 灯河.html','剪辑/一灯归-正片.otio','剪辑/一灯归-一分钟预告.otio','观看说明.md'):
        assert (D/ref).is_file()
    assert (D/'剧照/两界同天-8K.png').is_file() and (D/'剧照/两界同天.jpg').is_file()
    assert len(list((D/'原声').glob('*.wav')))==9
    editions={'一灯归-预告混音':60,'一灯归-动态海报混音':15,'一灯归-镜头分解配乐':60,'一灯归-两界同天':20}
    for p in (D/'原声').glob('*.wav'):
        a=sf.info(p)
        assert a.samplerate==48000 and a.frames==editions.get(p.stem,480)*SR and a.subtype=='PCM_24'
    cache={d['file']:d['sha256'] for d in movie_records}
    for row in catalog:
        p=D/('剧照' if 1<=row['id']<=24 else '')/row['name']
        assert p.stat().st_size==row['bytes'] and digest(p)==row['hash']
        cache[p.name]=row['hash']
    files=[p for p in sorted(D.rglob('*')) if p.is_file() and p.name!='文件校验.sha256' and not p.name.startswith('.') and '制作样片' not in p.parts]
    lines=[]
    for p in files:
        assert not p.is_symlink() and p.stat().st_size and '.partial' not in p.name
        hash_=cache.get(p.name) or digest(p)
        lines.append(hash_+'  '+str(p.relative_to(D))+'\n')
    (D/'文件校验.sha256').write_text(''.join(lines))
    print(len(files),'files',units(sum(p.stat().st_size for p in files)))
if __name__=='__main__':publish()
