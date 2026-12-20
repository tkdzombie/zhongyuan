"""Native, shorter-shutter still photography in each reel's immutable production scene."""
from deliver import *
SELECTION=[
(349,'秋尝'),(1250,'穿桥'),(1963,'朱砂鹤'),(2295,'一滴水'),(2457,'倒影'),
(3104,'鬼门关'),(3242,'衔环兽'),(3939,'酆都'),(4455,'奈何桥'),
(4821,'开道'),(5382,'回眸'),(6023,'望乡'),(6269,'来信'),(6999,'稻海'),
(7203,'双凤'),(7392,'后土'),(7628,'风起'),(8270,'倒悬'),(9406,'点睛'),(9479,'龙过两城'),
(9915,'后土临江'),(10415,'重逢'),(11226,'留一双筷'),(11391,'一灯归')]
def photos():
    return [(i+1,f,PLAN['reels'][f//960],s) for i,(f,s) in enumerate(SELECTION)]+[(0,302,'portrait','七月半'),(25,20,'cover','回家吃饭')]
def dims(i):
    if i==25:return 7680,4320
    return (7680,3216) if i else (4320,7680)
def title(i,s):
    if i==25:return '中元·一灯归-横版海报-8K.png'
    return f'{i:02d}-{s}-8K.png' if i else '中元·一灯归-竖版海报-8K.png'
def compile_output():
    exe=ROOT/'bin/still_output'
    src=HERE/'still_output.mm'
    if not exe.exists() or exe.stat().st_mtime<src.stat().st_mtime:
        sp.run(['clang++','-std=c++20','-fobjc-arc','-O2','-framework','Foundation','-framework','CoreGraphics','-framework','ImageIO',str(src),'-o',str(exe)],check=True)
    return exe
def check_image(o,w,h):
    import struct
    with o.open('rb') as fp:
        hdr=fp.read(29)
        assert hdr[:8]==b'\x89PNG\r\n\x1a\n'
        a,b,d,c=struct.unpack('>IIBB',hdr[16:26])
        assert (a,b,d,c)==(w,h,16,2),(o,a,b,d,c)
    assert o.stat().st_size>w*h*.12
def make(select,n=384):
    dest=VIDEOS/'stills';dest.mkdir(exist_ok=True)
    status=LOG/'stills';status.mkdir(exist_ok=True)
    exe=compile_output()
    groups={}
    for i,f,r,s in photos():
        if select and i not in select:continue
        w,h=dims(i)
        dst=dest/f'photo_{i:02d}.png'
        if dst.is_file():
            check_image(dst,w,h)
            continue
        groups.setdefault(r,[]).append((i,f,s,w,h,dst))
    for r,group in groups.items():
        t0=time.perf_counter()
        folder=ROOT if r=='cover' else ROOT/'cache'/('portrait' if r=='portrait' else 'reel_'+r)
        i,f,s,w,h,_=group[0]
        program=folder/'bin'/({0:'portrait',25:'cover'}.get(i,'yideng'))
        assert program.exists(),program
        print(stamp(),'START',r,len(group),'photos',flush=True)
        cmd=[program,'-w',str(w),'-h',str(h),'-n',str(n),'-sm','8192','-tex','2048','-vol','112','-shutter','.09375','-list',','.join(str(z[1])for z in group),'-raw','16']
        mux=[exe,str(w),str(h),*[z[5] for z in group]]
        lg=status/(r+'.log')
        with lg.open('wb') as log:
            log.write((' '.join(map(str,cmd))+'\n').encode());log.flush()
            a=sp.Popen(cmd,cwd=folder,stdout=sp.PIPE,stderr=log)
            b=sp.Popen(mux,stdin=a.stdout,stdout=log,stderr=log)
            a.stdout.close()
            br=b.wait();ar=a.wait()
        if ar or br:raise RuntimeError((r,ar,br,lg.read_text(errors='replace')[-1207:]))
        for i,f,s,w,h,d in group:
            check_image(d,w,h)
            print(stamp(),'PHOTO',i,s,d.stat().st_size,flush=True)
        print(stamp(),'ELAPSED',r,round(time.perf_counter()-t0,2),flush=True)
    out=[]
    for i,f,r,s in photos():
        d=dest/f'photo_{i:02d}.png'
        if not d.is_file():continue
        check_image(d,*dims(i))
        out.append(dict(id=i,name=title(i,s),file=d.name,reel=r,frame=f,hash=digest(d),bytes=d.stat().st_size))
    (dest/'catalog.json').write_text(json.dumps(out,ensure_ascii=False,indent=2))
    print('FILES',len(out),'ready',flush=True)
def receive(folder):
    src=Path(folder)
    for item in json.loads((src/'catalog.json').read_text()):
        dst=ROOT/'film'/('剧照' if 1<=item['id']<=24 else '')/item['name']
        srcfile=src/item['file']
        if not srcfile.exists() and dst.exists():
            assert digest(dst)==item['hash']
            continue
        assert srcfile.stat().st_size==item['bytes'] and digest(srcfile)==item['hash']
        dst.parent.mkdir(exist_ok=True)
        srcfile.replace(dst)
        print('ok',dst.name,flush=True)
if __name__=='__main__':
    ap=argparse.ArgumentParser()
    ap.add_argument('ids',nargs='*',type=int)
    ap.add_argument('--receive')
    ap.add_argument('--n',type=int,default=384)
    opt=ap.parse_args()
    if opt.receive:receive(opt.receive)
    else:make(opt.ids,opt.n)
