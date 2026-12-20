"""Convert our six Metal directions to one cylindrical reflection texture."""
from pathlib import Path
import numpy as np,cv2
from PIL import Image
R=Path(__file__).resolve().parents[2]
F=R/'cache/lamps'
def render(w=5120,h=800):
    cmap=np.zeros((h,w,3),'f')
    weight=np.zeros((h,w,1),'f')
    for i in range(6):
        path=F/f'city_{i:05}.png'
        img=cv2.imread(str(path),cv2.IMREAD_COLOR)
        assert img.shape==(1248,1600,3)
        phi=(np.arange(w,dtype='f')+.5)*(2*np.pi/w)-np.pi
        y=.48*((np.arange(h,dtype='f')+.5)*2/h-1)
        # shortest difference from yaw i*60 degrees
        delta=(phi-(i/6)*np.pi*2+np.pi)%(np.pi*2)-np.pi
        sub=abs(delta)<np.deg2rad(37.)
        a=delta[sub];lens=np.float32(800/np.tan(np.deg2rad(39.5)))
        x=799.5+lens*np.tan(a)
        v=623.5+y[:,None]*(lens/np.cos(a))[None,:]
        assert v.min()>=0 and v.max()<1248
        u=np.repeat(x[None,:],h,axis=0)
        col=cv2.remap(img,u,v,interpolation=cv2.INTER_LANCZOS4)
        ratio=np.clip((.636-abs(a))/.212,0,1)
        strength=(ratio*ratio*(3-2*ratio))[None,:,None]
        cmap[:,sub]+=col*strength;weight[:,sub]+=strength
    assert weight.min()>.47
    raw=np.clip(np.round(cmap/weight),0,255).astype('u1')
    face=Image.fromarray(raw[:,:,::-1])
    face.save(F/'river.webp',quality=96,method=6)
    face.resize((1700,266),Image.Resampling.LANCZOS).save(F/'proof.jpg',quality=96)
    print(w,h,(F/'river.webp').stat().st_size)
if __name__=='__main__':render()
