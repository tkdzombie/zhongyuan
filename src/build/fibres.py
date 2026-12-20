"""Material authoring for paper props, brocade bands, inscriptions & hand-set type."""
from PIL import Image,ImageFont,ImageDraw,ImageFilter
from pathlib import Path
import numpy as np, math
from scipy.ndimage import gaussian_filter
D=Path('assets/detail')
D.mkdir(parents=True,exist_ok=True)
fontdir=Path('/System/Library/AssetsV2/com_apple_MobileAsset_Font8')
def font(n,s,index=0):
    p=next(fontdir.glob('*/AssetData/'+n+'.ttc'),Path('/System/Library/Fonts/Supplemental/'+n+'.ttc'))
    return ImageFont.truetype(str(p),int(s),index)
rng=np.random.default_rng(7715)
n=2048
def write(a,nm):
    a.save(D/(nm+'.png'),compress_level=3)
def ricepaper(n=2048):
    a=np.full((n,n),231,np.float32)
    for f,m in [(1,10),(2,6),(4,4),(7,3),(15,3),(31,2),(85,4),(179,2)]:
        b=rng.normal(0,1,(n,n)).astype('f4')
        if f>1:
            b=gaussian_filter(b if f<=15 else b[::8,::8],f if f<=15 else f/8,mode='wrap')
            b/=b.std()
            if f>15: b=np.asarray(Image.fromarray(b).resize((n,n),3))
        a+=m*b
    a=Image.fromarray(np.uint8(np.clip(a,0,255))).convert('RGB');d=ImageDraw.Draw(a,'RGBA')
    for i in range(23550):
        x,y=rng.uniform(0,n,2);b=rng.uniform(0,np.pi*2);l=rng.uniform(1,26)**1.18
        col=(104,67,38,int(rng.integers(6,53))) if i%2 else (255,252,229,int(rng.integers(35,98)))
        d.line([(x+l*math.cos(b)*k/4+3*math.sin(k/3),y+l*math.sin(b)*k/4+1.4*math.cos(k)) for k in range(5)],fill=col,width=int(rng.integers(1,3)))
    return a
def printpage(a):
    im=a.copy()
    d=ImageDraw.Draw(im,'RGBA')
    for sy in [211,218,1809,1816]:d.line((75,sy,n-76,sy),fill=(157,78,40,85),width=3)
    for sx in range(118,2000,166):d.line((sx,218,sx,1809),fill=(162,73,34,90),width=2)
    pen=font('Hannotate',141,2)
    for j,(s,y) in enumerate([('婆婆',332),('今年的新米',532),('給妳盛好了',540),('回家吃飯',486)]):
        x=1857-j*332
        for i,c in enumerate(s):
            dx=int(rng.integers(-12,12));dy=int(rng.integers(-12,12))
            d.text((x+dx,y+dy+i*150),c,font=pen,fill=(31,32,38,243),anchor='mm')
    for i,c in enumerate('七月半'):
        d.text((319,1344+i*103),c,font=font('Xingkai',110),anchor='mm',fill=(33,34,32,238))
    d.rounded_rectangle([266,1627,373,1740],radius=7,outline=(158,29,21,226),width=8)
    d.text((319,1682),'安',anchor='mm',font=font('Libian',89),fill=(160,37,23,202))
    write(im,'letter')
def signs():
    im=Image.new('RGB',(2048,2048),(19,15,13));d=ImageDraw.Draw(im)
    for j,s in enumerate(['鬼門關','酆都','奈何橋','望鄉臺','天子殿','皇地祇','后土','歸']):
        for x,c in enumerate(s):
            xx=1024+int((x-(len(s)-1)*.5)*527)
            d.text((xx-4,256*j+133),c,anchor='mm',font=font('Xingkai',230,1),fill=(105,59,24),stroke_width=2)
            d.text((xx,256*j+129),c,anchor='mm',font=font('Xingkai',230,1),fill=(255,197,107),stroke_width=1)
    write(im,'signs')
def ornaments():
    im=Image.new('RGB',(2048,2048),(27,17,11));d=ImageDraw.Draw(im)
    for i in range(16):
        for j in range(16):
            x,y=i*128+64,j*128+64
            for m in range(3):
                b=m*10;col=[(151,81,28),(225,162,83),(192,118,45)][m]
                d.rectangle((x-62+b,y-62+b,x+62-b,y+62-b),outline=col,width=[5,7,3][m])
            pts=[(-34,-33),(32,-33),(32,31),(-32,31),(-32,-18),(18,-18),(18,18),(-15,18),(-15,-3),(3,-3),(3,5)]
            d.line([(x+i,y+j) for i,j in pts],fill=(243,173,87),width=8)
    write(im,'frieze')
    im=Image.new('RGB',(2048,2048),(10,9,8));d=ImageDraw.Draw(im)
    for i in range(-1,10):
        for j in range(-1,10):
            x,y=i*256+(j%2)*128,j*256
            for k in range(8):
                a=k*math.pi*.25
                def tr(u,v):return (x+u*math.cos(a)-v*math.sin(a),y+u*math.sin(a)+v*math.cos(a))
                for q in [123,89,67]:
                    d.line([tr(q*math.sin(t*math.pi/80),q*.157*math.sin(t*math.pi/40)*math.sin(t*math.pi/80)**.33) for t in range(81)],fill=(244,184,99),width=5)
                d.line([tr(u*168,u*42*math.sin(u*6.28)) for u in np.linspace(.15,1,81)],fill=(209,129,59),width=5)
            for r in (37,30,23,9):d.ellipse([x-r,y-r,x+r,y+r],outline=(250,192,119),width=4)
    write(im,'filigree')
def scripts(a):
    im=a.copy();d=ImageDraw.Draw(im,'RGBA')
    for j in range(12):
        x=94+j*166
        d.line([x-70,53,x-70,1977],fill=(172,38,23,95),width=2)
        for i in range(20):
            if rng.random()<.14:continue
            c=rng.choice(list('天地玄黃宇宙洪荒日月盈昃辰宿列張寒來暑往秋收冬藏閏餘成歲律呂調陽雲騰致雨露結為霜金生麗水玉出崑岡'))
            d.text((x,104+i*94),c,font=font('Xingkai',85,1),anchor='mm',fill=(41,28,20,int(rng.integers(135,201))))
    write(im,'manuscript')
    im=a.copy();d=ImageDraw.Draw(im,'RGBA')
    for k in (57,82,112):d.rectangle([k,k,2047-k,2047-k],outline=(183,44,19,201),width=9)
    for i,c in enumerate('平安'): d.text((1024,571+i*904),c,font=font('Xingkai',860),fill=(171,35,23,231),anchor='mm')
    write(im,'ward')
if __name__=='__main__':
    a=ricepaper();write(a,'paper');printpage(a);signs();ornaments();scripts(a)
