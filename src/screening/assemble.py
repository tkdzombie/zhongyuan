"""Offline film programme. All viewing materials originate in the production, including the lettering."""
from pathlib import Path
from io import BytesIO
import subprocess as sp, os, base64, json, time, sys, argparse, csv
import numpy as np, soundfile as sf
from PIL import Image
HERE=Path(__file__).resolve().parent
R=HERE.parent.parent
sys.path.insert(0,str(R/'src/workshop'))
from passes import CARDS,clip
P=json.loads((R/'src/finish/plan.json').read_text())
D=R/'cache/screening'
D.mkdir(parents=True,exist_ok=True)
FF=R/'bin/ffmpeg'
MEDIA=['4K.mp4','高清.mp4','一分钟预告-4K.mp4','三维镜头分解.mp4','动态海报-手机.mp4','动态海报-4K.mp4','ProRes-HQ.mov']
TRACKS=['原创配乐','环境与动作音效','电影混音-立体声','电影混音-5.1']
CHOICE=[2003,229,1262,3252,3944,6012,7192,7392,8277,9406,9915,11389]
POSTERS=[349,1047,1963,3104,3939,5382,6269,7392,8270,9406,9915,11226]
TEXT=[
 '七月半。她照旧给婆婆盛了一碗新米，桌边空着一把椅子。',
 '列车从亮着灯的窗口驶过。桥下，一盏红莲灯正要下水。',
 '一只折过无数次的纸鹤，载着那一点朱砂，穿过江面的倒影。',
 '铜钱沉向水底，石阶尽头的衔环兽睁开金色的眼睛。',
 '沿悬崖而上的灯火照出十殿。一只渡船驶向奈何桥。',
 '鼓声压过檐铃。列车冲入重楼深处，纸页飞向一面圆镜。',
 '她低头看掌心的鹤。镜子那边，家里的饭还冒着热气。',
 '一粒米落回泥土，金色谷浪越过山脊，后土从稻海中升起。',
 '万鹤越过水面，山城的天际线之上悬起另一座城。',
 '车轮、钟声和锁链落在同一拍。满江的灯在夜色中长出鳞片。',
 '后土俯身临江，窗灯一盏盏亮起。一只纸鹤停在半空。',
 '天亮了。她再看向那只饭碗时，碗边多了一点红。']
def inline(data):return 'data:image/webp;base64,'+base64.b64encode(data).decode()
def webp(source,q=89):
    if isinstance(source,Path):source=Image.open(source)
    buf=BytesIO()
    source.convert('RGB').save(buf,'WEBP',quality=q,method=5)
    return buf.getvalue()
def cached(name,source,make):
    out=D/(name+'.webp')
    if not out.is_file() or out.stat().st_mtime<source.stat().st_mtime:
        temp=out.with_suffix('.part')
        temp.write_bytes(make());temp.replace(out)
    return inline(out.read_bytes())
def poster(p,q):return cached(p.stem,p,lambda:webp(p,q))
def frame(f,n,size,label):
    w,h=size
    def read():
        matrix='in_color_matrix=bt709:in_range=tv:out_range=full:' if f.suffix=='.mp4' or f.name.endswith('ProRes-HQ.mov') else ''
        graph=f'scale={w}:{h}:{matrix}flags=lanczos+accurate_rnd+full_chroma_int,format=rgb24'
        data=sp.check_output([FF,'-nostdin','-hide_banner','-loglevel','error','-xerror','-threads','3','-filter_threads','2',
            '-ss',f'{n/24:.9f}','-i',f,'-vf',graph,'-map','0:v:0','-frames:v','1','-f','rawvideo','-c:v','rawvideo','-threads','2','-'])
        assert len(data)==w*h*3
        return webp(Image.frombytes('RGB',(w,h),data),91 if w>1000 else 86)
    return cached(label+f'_{w}_{n}_'+f.stem,f,read)
def wave(p):
    out=D/(p.stem+'.json')
    if not out.is_file() or out.stat().st_mtime<p.stat().st_mtime:
        bins=[]
        with sf.SoundFile(p) as audio:
            assert audio.frames==48000*480 and audio.samplerate==48000
            for a in audio.blocks(blocksize=48000*8,dtype='float32'):
                rms=np.sqrt(np.mean(np.square(a.reshape(16,-1)),axis=1))
                bins.extend(np.clip((50+20*np.log10(np.maximum(1e-10,rms)))/40,.012,1).round(3).tolist())
        assert len(bins)==960
        out.write_text(json.dumps([round(v,3) for v in bins]))
    return json.loads(out.read_text())
def collect(review,advance=False):
    def source(n):
        k=P['reels'][n//960]
        p=R/'test'/(k+'.mp4')
        if p.exists():return p
        if not review:raise FileNotFoundError(p)
        return R/'test'/(k[3:].upper()+'.mp4')
    data={'hero':poster(D/'cover_00005.png',93),'title':poster(D/'foil_00010.png',96)}
    files=['中元·一灯归-'+i for i in MEDIA]
    files+=['原声/一灯归-'+i+'.wav' for i in TRACKS]
    files.append('中元·一灯归-一分钟预告-分享版.mp4')
    files+=['中元·一灯归-两界同天-高清.mp4','中元·一灯归-两界同天-4K.mov']
    ears=['中元·一灯归-耳机版-4K.mov','原声/一灯归-耳机空间混音.wav']
    if all((R/'film'/q).exists() for q in ears):files+=ears
    elif not (advance or review):raise FileNotFoundError(ears)
    data['files']=files
    if not review:
        for i,f in enumerate(files):
            if advance and i in (4,5,12,13) and not (R/'film'/f).is_file():
                files[i]=None
                continue
            assert (R/'film'/f).is_file(),f
    def picture(n,size,label):
        master=R/'film'/files[6]
        if master.is_file():return frame(master,n,size,label)
        return frame(source(n),n%960,size,label)
    data['chapters']=[]
    for j,n in enumerate(POSTERS):
        print('Chapter',j+1,flush=True)
        data['chapters'].append(dict(start=j*40,title=P['chapters'][j],info=TEXT[j],bpm=P['bpm'][j],
          thumb=picture(n,(960,402),'tracks'),cuts=[s for s in P['shots'] if s['start']//960==j]))
    data['passes']=[]
    for i,n in enumerate(CHOICE):
        print('Scene',i+1,flush=True)
        start,_,title,info,_=CARDS[i]
        assert 0<=n-start<120
        shot=next(s['shot'] for s in P['shots'] if s['start']<=n<s['start']+s['length'])
        size=(1920,804)
        view=[frame(clip(i,p),n-start,size,'model') for p in (3,4)]
        view.append(picture(n,size,'beauty'))
        data['passes'].append(dict(n=n,label=title,text=info,code=shot,view=view))
    data['sound']=[wave(R/'film'/f) for f in files[7:11]]
    if len(files)>15:data['sound'].append(wave(R/'film'/files[15]))
    data['cues']=[]
    with (R/'doc/声画同步表.csv').open(encoding='utf-8-sig') as io:
        for row in list(csv.reader(io))[1:]:
            f,a,tc,shot,chapter,title,role,label,bpm,beat,drift=row
            data['cues'].append([int(f),int(a),shot,chapter,title,int(role!='配乐'),label,int(bpm)])
    assert len(data['cues'])==225
    data['photos']=[]
    rows=json.loads((R/'production/stills.json').read_text())
    assert len(rows)==26
    for line in sorted(rows,key=lambda q:(q['id'] not in range(1,25),q['id'])):
        i,n=line['id'],line['frame']
        if i in range(1,25):
            src='剧照/'+line['name']
            text=line['name'].split('-')[1]
            shot=next(s['shot'] for s in P['shots'] if s['start']<=n<s['start']+s['length'])
        else:
            src=line['name']
            text='横版海报' if i else '竖版海报'
            shot=''
        still=R/'film'/src
        assert still.exists() and still.stat().st_size==line['bytes']
        def make():
            rgb=Image.open(still)
            rgb.thumbnail((1800,1680),Image.Resampling.LANCZOS)
            return webp(rgb,91)
        thumb=cached('photo_'+str(i)+'_'+line['hash'][:8],still,make)
        data['photos'].append(dict(src=src,img=thumb,shot=shot,frame=n,label=text))
    clean='剧照/两界同天-8K.png'
    still=R/'film'/clean
    if still.is_file():
        def image_wide():
            rgb=Image.open(still)
            rgb.thumbnail((2048,1152),Image.Resampling.LANCZOS)
            return webp(rgb,93)
        data['photos'].insert(24,dict(src=clean,img=cached('landscape',still,image_wide),
                                      shot='',frame=0,label='两界同天'))
    assert (R/'film/三维道具/一灯归 · 灯河.html').exists()
    return data
def render(review=False,advance=False):
    data=collect(review,advance)
    result=(HERE/'programme.html').read_text()
    for name in ['programme.css','programme.js']:
        result=result.replace('@@'+name+'@@',(HERE/name).read_text())
    result=result.replace('@@reels@@',json.dumps(data,separators=(',',':'),ensure_ascii=False).replace('</','<\\/'))
    assert '@@' not in result
    name='一灯归 · 放映册.html'
    dest=R/('cache/screening/mock' if review else 'film')/name
    dest.parent.mkdir(exist_ok=True,parents=True)
    if review:
        # Local preview for checking layout and playback before all editions have arrived.
        for linkname in ['三维道具','剧照']+[q['src'] for q in data['photos'] if not q['shot'] and '/' not in q['src']]:
            link=dest.parent/linkname
            if link.is_symlink():link.unlink()
            link.symlink_to(R/'film'/linkname)
        for i,f in enumerate(data['files']):
            link=dest.parent/f
            link.parent.mkdir(exist_ok=True,parents=True)
            if link.is_symlink():link.unlink()
            target=R/'film'/f
            if not target.exists() and i==11:
                target=R/'cache/incoming/check_HD.mp4'
            elif not target.exists() and i>=12:
                target=R/'test/orbit_preview.mp4'
            elif not target.exists():
                target=[R/'cache/incoming/check_4K.mp4',R/'cache/incoming/check_HD.mp4',R/'test/teaser_preflight.mp4',R/'cache/workshop/card_01.mp4',R/'test/poster_animatic.mp4',R/'test/poster_animatic.mp4',R/'cache/incoming/check_HQ.mov'][i]
            link.symlink_to(target)
    tmp=dest.with_suffix('.tmp')
    tmp.write_text(result)
    tmp.replace(dest)
    print(dest,dest.stat().st_size,flush=True)
if __name__=='__main__':
    ap=argparse.ArgumentParser()
    ap.add_argument('--preview',action='store_true')
    ap.add_argument('--cache',action='store_true')
    ap.add_argument('--advance',action='store_true',help='Only expose the vertical supplement when available')
    args=ap.parse_args()
    if args.cache:collect(True)
    else:render(args.preview,args.advance)
