"""Woven reed seat and the print on an enamel tea tin."""
from fibres import *
N=2048
def reed():
 y,x=np.mgrid[:N,:N].astype('f4')
 u=(x-y)*26/N
 v=(x+y)*26/N
 above=(np.floor(u)+np.floor(v))%2==0
 across=np.where(above,v,u)
 along=np.where(above,u,v)
 strand=np.sin(np.pi*(across%1))**.66
 bed=np.sin(np.pi*(along%1))**.66
 warp=rng.uniform(-18,14,52)[np.int32(np.floor(across))%52]
 tone=116+85*strand+32*bed+13*np.sin(across*43)+warp+4.6*rng.normal(size=x.shape)
 tone-=np.maximum(0,1-strand*2.7)*(56-31*bed)
 c=np.stack([tone*1.04,tone,tone*.93],2)
 write(Image.fromarray(np.uint8(c.clip(0,255))),'fabric')
def jar():
 im=Image.new('RGB',(1024,1024),(251,229,186))
 d=ImageDraw.Draw(im)
 c=(121,21,11)
 for i in (21,42,97,109):
  d.rectangle([i,i,1023-i,1023-i],outline=c,width=11 if i==21 else 6)
 for i in range(16):
  a=i*2*math.pi/16
  x=512+361*math.cos(a);y=512+361*math.sin(a)
  d.ellipse((x-13,y-13,x+13,y+13),fill=c)
 for i,t in enumerate('龍井'):
  d.text((513,336+344*i),t,font=font('Xingkai',374,1),fill=(34,59,32),anchor='mm')
 im.save('assets/art/dragon.png')
 Path('assets/art/dragon.txt').write_text('龍井茶罐標籤，原創程序紋樣。由 src/build/reed.py 繪製。')
if __name__=='__main__':reed();jar()
