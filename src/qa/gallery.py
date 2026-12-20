"""Review and index the high-resolution photographs. Never modify a source photograph."""
from pathlib import Path
from PIL import Image,ImageDraw,ImageFont
import hashlib, json, sys, os, numpy as np, cv2, csv
from registry import digest, shot_for, fmt, R
sys.path.insert(0,str(R/'src/workshop'))
from design import font_file
cv2.setNumThreads(3)
F=Path('film'); A=R/'test/gallery'; A.mkdir(exist_ok=True,parents=True)
def inspect(row):
    i=row['id'];p=F/('剧照' if i in range(1,25) else '')/row['name']
    assert row['bytes']==p.stat().st_size and row['hash']==digest(p),p
    with Image.open(p) as im:
        # ImageIO writes the standard PNG sRGB chunk for the built-in sRGB colour space.
        color='sRGB' if 'srgb' in im.info else ('ICC' if im.info.get('icc_profile') else None)
        assert color and abs(im.info['dpi'][0]-300)<.05
        wh={0:(4320,7680),25:(7680,4320)}.get(i,(7680,3216))
        assert im.size==wh,(im.size,wh)
        im.verify()
    bgr=cv2.imread(str(p),cv2.IMREAD_UNCHANGED)
    assert bgr is not None and bgr.dtype==np.uint16 and bgr.shape==(wh[1],wh[0],3)
    y=cv2.cvtColor(bgr,cv2.COLOR_BGR2GRAY)
    assert y.mean()>600 and y.max()>16000
    a=dict(id=i,width=wh[0],height=wh[1],mean=float(y.mean()/65535),
        white_fraction=float(np.mean(y>=65530)),black_fraction=float(np.mean(y<8)),
        frame=row['frame'],color=color)
    for k in range(3):assert len(np.unique(bgr[::7,::7,k]))>1000
    for tag,width,height in [('small',960,round(960*wh[1]/wh[0])),('medium',2160 if i else 1152,round((2160 if i else 1152)*wh[1]/wh[0]))]:
        small=cv2.resize(bgr,(width,height),interpolation=cv2.INTER_AREA)
        path=A/(tag+'_'+str(i).zfill(2)+'.jpg')
        assert cv2.imwrite(str(path),cv2.convertScaleAbs(small,alpha=1/257),[cv2.IMWRITE_JPEG_QUALITY,96])
    if i in (0,25):
        # A lightweight 8-bit web cover from the 16-bit rendered original.
        web=cv2.resize(bgr,(1920,1080) if i==25 else (1080,1920),interpolation=cv2.INTER_AREA)
        out=F/'剧照'/('一灯归-横版封面.jpg' if i==25 else '一灯归-竖版封面.jpg')
        rgb=cv2.cvtColor(cv2.convertScaleAbs(web,alpha=1/257),cv2.COLOR_BGR2RGB)
        Image.fromarray(rgb).save(out,quality=96,subsampling=0,optimize=True)
    print(row['name'],wh,round(a['mean'],3),'white',round(100*a['white_fraction'],3),'%',flush=True)
    return a

def catalog(ls):
    out_dir=F/'剧照'
    w,h=800,335
    dx,dy=25,93
    cols,rows=4,6
    margin=81
    top=181
    page=Image.new('RGB',(margin*2+cols*w+(cols-1)*dx,top+rows*(h+dy)+35),'#07151f')
    draw=ImageDraw.Draw(page)
    def put(pos,words,col='#fbe8c1',font='Songti',size=32,anchor='lm',face=1):
        f=ImageFont.truetype(str(font_file(font)),size,face)
        draw.text(pos,words,font=f,fill=col,anchor=anchor)
    put((margin,85),'中元 · 一燈歸',font='Xingkai',size=77)
    put((page.width-margin,90),'二十四帧  /  剧照索引',col='#e2c199',size=40,anchor='rm')
    rows_=[]
    for row in ls:
        if not 1<=row['id']<=24:continue
        i=row['id']-1;f=row['frame'];s,_=shot_for(str(f))
        x=margin+(i%cols)*(w+dx);y=top+(i//cols)*(h+dy)
        thumb=A/('small_'+str(i+1).zfill(2)+'.jpg')
        with Image.open(thumb) as pic:page.paste(pic.resize((w,h),Image.Resampling.LANCZOS),(x,y))
        label=row['name'].split('-')[1]
        put((x+1,y+h+35),str(i+1).zfill(2),col='#ceaa75',font='mono',size=25,face=0)
        put((x+60,y+h+35),label,size=33)
        put((x+w-1,y+h+35),s['shot']+'   '+fmt(f),col='#b6c8cd',font='mono',size=23,anchor='rm',face=0)
        rows_.append([i+1,row['name'],s['shot'],fmt(f),f,s['name'],row['reel']])
    assert len(rows_)==24
    page.save(out_dir/'00-剧照索引.jpg',quality=95,subsampling=0,optimize=True)
    with open('doc/剧照索引.csv','w',encoding='utf-8-sig',newline='') as f:
        w=csv.writer(f);w.writerow(['序号','剧照文件','镜号','时码 24 fps','原始帧号','镜头名','版本'])
        w.writerows(rows_)

if __name__=='__main__':
    manifest=json.loads(Path('production/stills.json').read_text())
    assert len(manifest)==26 and {r['id'] for r in manifest}==set(range(26))
    qc=[inspect(row) for row in manifest]
    Path('log/export/stills.json').write_text(json.dumps(qc,indent=1))
    catalog(manifest)
