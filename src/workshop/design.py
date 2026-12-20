"""Editorial design for the independent process film."""
from pathlib import Path
import numpy as np,cv2,math
from PIL import Image,ImageDraw,ImageFont
from functools import lru_cache
from passes import CARDS,W,H
from prep import ROOT
import sys
sys.path.insert(0,str(ROOT/'src'))
from timeline import fmt,frames

@lru_cache(None)
def letterface(name,size,i):
    return ImageFont.truetype(str(font_file(name)),size,i)
def font_file(n):
    folder=Path('/System/Library/AssetsV2/com_apple_MobileAsset_Font8')
    if n=='mono':return Path('/System/Library/Fonts/SFNSMono.ttf')
    return next(folder.glob('*/AssetData/'+n+'.ttc'),Path('/System/Library/Fonts/Supplemental/'+n+'.ttc'))
def fade(u):
    y=np.clip(u,0.,1.);return y*y*(3.-2.*y)
def cc(c):return tuple(int(z) for z in c)
def mix(a,b,q):return cc(np.float64(a)*(1-q)+np.float64(b)*q)
BAND=(1080-H)//2
GOLD=(211,170,107)
FAWN=(239,216,173)
IVORY=(235,232,218)
COPPER=(174,132,84)
FOG=(145,157,155)
CHAR=(11,15,17)
class Slate:
    def __init__(self,sy=3):
        self.s=sy
        self.im=Image.new('RGB',(W*sy,BAND*sy),CHAR)
        self.ink=ImageDraw.Draw(self.im)
    def xy(self,p):return tuple(round(z*self.s) for z in p)
    def line(self,a,b,fill=GOLD,width=1.):
        self.ink.line([self.xy(a),self.xy(b)],fill,width=max(1,int(width*self.s)))
    def letters(self,x,y,what,face='Songti',k=6,z=32,gap=1,fill=IVORY,anchor='left'):
        size=int(z*self.s)
        f=letterface(face,size,k)
        widths=[f.getlength(s) for s in what]
        total=sum(widths)+gap*self.s*(len(what)-1)
        pos=x*self.s-(total if anchor=='right' else total/2 if anchor=='center' else 0)
        bbox=f.getbbox(what)
        baseline=y*self.s-(bbox[1]+bbox[3])/2
        for w,s in zip(widths,what):
            self.ink.text((pos,baseline),s,font=f,fill=fill)
            pos+=w+gap*self.s
        return x+total/self.s
    def crane(self,x,y,size):
        xy=lambda a,b:self.xy((x+size*a/100.,y+size*b/100.))
        def poly(pts,c):self.ink.polygon([xy(a,b) for a,b in pts],fill=c)
        self.ink.ellipse([xy(0,0),xy(100,100)],fill=(173,44,27))
        self.ink.ellipse([xy(2,2),xy(98,98)],outline=(205,72,48),width=self.s)
        poly([(48,72),(61,31),(65,58)],(221,175,131))
        poly([(64,58),(74,32),(81,34),(88,47),(77,40),(66,66)],(249,228,186))
        poly([(56,68),(12,37),(37,68)],(234,201,151))
        poly([(18,29),(45,68),(70,65)],(255,238,197))
        poly([(18,29),(48,46),(70,65)],(237,207,161))
        poly([(44,70),(55,59),(70,66),(59,75)],(255,235,184))
    def end(self):return np.array(self.im.resize((W,BAND),Image.Resampling.LANCZOS))
@lru_cache(16)
def design(j):
    begin,code,head,info,eng=CARDS[j]
    top=Slate()
    top.crane(62,39,63)
    span=top.letters(149,69,'中元 · 一燈歸',k=2,z=40,gap=4.6,fill=FAWN)
    top.line((span+31,50),(span+31,89),fill=(87,80,66),width=1.35)
    top.letters(span+64,70,'三维镜头分解',face='PingFang',k=3,z=25,gap=5.7,fill=(196,192,174))
    top.line((1648,56),(1648,82),fill=(95,89,72))
    top.letters(1484,69,'正片',face='PingFang',k=3,z=21,gap=4.6,fill=FOG,anchor='right')
    top.line((0,137.61),(1920,137.61),fill=(61,52,39))
    base=Slate()
    base.line((0,.41),(1920,.41),fill=(61,52,39))
    base.letters(65,69,f'{j+1:02d}',face='Didot',k=1,z=47,gap=.7,fill=GOLD)
    base.letters(148,68,head,k=1,z=41,gap=5.1,fill=IVORY)
    base.line((321,49),(321,89),fill=(107,89,71))
    right=base.letters(357,69,info,face='PingFang',k=3,z=28,gap=1.24,fill=(219,221,208))
    assert right<1450,(right,info)
    off=(76,86,84)
    def lamp(amt):
        for i,(name,c) in enumerate([('线框',(121,194,197)),('素模',IVORY),('正片',GOLD)]):
            x=1527+i*129
            tint=mix(off,c,amt)
            base.letters(x,66,name,face='PingFang',k=7,z=24,gap=3.27,fill=tint)
            base.line((x,96),(x+51,96),tint,width=2.)
            if i<2:base.line((x+77,66),(x+102,66),(64,66,61))
        return base.end()
    return top.end(),lamp(0.),lamp(1.)
def clock_label(f):
    shot=next(chr(65+a)+f'{k+1:02d}' for a,k,s,d,_,_ in frames() if s<=f<s+d)
    box=Image.new('RGB',(365*3,56*3),CHAR)
    d=ImageDraw.Draw(box)
    d.line((3*144,3*16,3*144,3*42),fill=(95,89,72),width=3)
    for start,z,c,ss,k in [(110,26,GOLD,shot,18),(350,25,IVORY,fmt(f),20)]:
        face=letterface('mono',z*3,0)
        for i,ch in enumerate(reversed(ss)):
            d.text(((start-9-i*k)*3,3*29),ch,anchor='mm',font=face,fill=c)
    return np.asarray(box.resize((365,56),Image.Resampling.LANCZOS))
def banners(j,n,weights):
    top,off,on=design(j)
    top=top.copy()
    top[40:96,1504:1869]=clock_label(CARDS[j][0]+n)
    low=off.copy()
    for i,v in enumerate(weights):
        x=1521+i*129
        z=float(fade(v*2.7))
        low[:,x:x+68]=cv2.addWeighted(off[:,x:x+68],1-z,on[:,x:x+68],z,0.)
    return top,low
# Gold is a moving boundary, not a drawn edge on any model.
@lru_cache(12)
def pattern(j):
    x=np.linspace(0.,1.,W,dtype='f')[None,:]
    y=np.linspace(0.,1.,H,dtype='f')[:,None]
    if j==7:return np.broadcast_to(2.*np.abs(x-.5),(H,W))
    if j==8:return np.broadcast_to(1.-np.abs(2*y-1.),(H,W))
    if j==4:return np.broadcast_to(1.-y,(H,W))
    if j in [2,5,9]:x=1.-x
    return np.broadcast_to(x,(H,W))
def layout(j,n):
    def k(t,d):return float(fade((n-t)/d))*1.08-.04
    if j==0: return k(14,53),k(39,52)
    if j==1: return k(15,31),k(54,31)
    if j==2: return k(5,37),k(26,38)
    if j==3: return k(10,31),k(56,31)
    if j==4: return k(9,49),k(35,53)
    if j==5: return k(-4,33),k(46,41)
    if j==6: return k(4,30),k(46,27)
    if j==7: return k(12,43),k(37,41)
    if j==8: return k(6,39),k(26,54)
    if j==9: return k(3,26),k(26,32)
    if j==10:return k(-3,41),k(17,50)
    return k(-4,26),k(16,26)
def render(j,n,wire,clay,color):
    z=pattern(j)
    a,b=layout(j,n)
    # z<second sweep is final, z<first is the clay pass. Leave all untouched pixels in native colour.
    v=wire.copy()
    def swipe(t,src,hot):
        nonlocal v
        if t<-.01:return
        if t>1.01:
            v=src.copy();return
        width=H*.5 if j==8 else W*.5 if j==7 else H if j==4 else W
        u=(z-t)*width
        m=cv2.compare(u,0,cv2.CMP_LT)
        cv2.copyTo(src,m,v)
        # One fine guiding stroke with a 7px halation.
        pos=np.nonzero(np.abs(u)<16)
        s=np.abs(u[pos])[:,None]
        mix=fade((1.49-s)/1.06)*.863+.107*np.exp(-s*.19)
        v[pos]=np.round(v[pos]*(1.-mix)+np.array(hot)*mix).astype('uint8')
    swipe(a,clay,(219,207,173))
    swipe(b,color,(255,193,97))
    top,low=banners(j,n,(1.-a,a-b,b))
    total=np.vstack((top,v,low))
    if j==0 and n<12:total=cv2.convertScaleAbs(total,alpha=float(fade(n/12.)))
    if j==11 and n>94:total=cv2.convertScaleAbs(total,alpha=float(fade((119.-n)/25.)))
    return total
