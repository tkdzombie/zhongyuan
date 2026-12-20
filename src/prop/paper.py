"""Re-evaluate the pigment, fibres and luminous ink of core.metal on a UV grid for Quick Look."""
from pathlib import Path
import numpy as np
from PIL import Image
import os
R=Path(__file__).resolve().parents[2]
D=R/'cache/prop'
T=D/'Maps'
T.mkdir(parents=True,exist_ok=True)
def ss(a,b,q):
    u=np.clip((q-a)/(b-a),0,1)
    return u*u*(3-2*u)
def sat(v):return np.clip(v,0.,1.)
def fract(v):return v-np.floor(v)
def rgb(v):return np.array(v,'f')
def encode(z):return np.where(z<=.0031308,z*12.92,1.055*sat(z)**(1/2.4)-.055)
def output(p,c):
    a=(255*sat(encode(c))+.5).astype('u1')
    Image.fromarray(a).save(T/(p+'.png'),compress_level=5)
def coords(n):
    t=(np.arange(n,dtype='f')+.5)/n
    return t[None,:],t[:,None]
def fiber(n):
    # Use the same handmade paper scan as the feature, sampled at a consistent scale.
    p=Image.open(R/'assets/detail/paper.png').resize((n,n),Image.Resampling.LANCZOS)
    return (np.asarray(p,dtype='f').mean(axis=2)/255)**2.18
def chart():
    ls={}
    for line in (D/'materials.tsv').read_text().splitlines():
        name,*xs=line.split('\t')
        count,r,g,b,rough,metal,glow,*uv=map(float,xs)
        ls[name]=dict(count=int(count),tint=rgb([r,g,b]),rough=rough,metal=metal,glow=glow,data=uv)
    return ls
def cast():
    a=chart()
    n=1024
    u,v=coords(n)
    h=1-v
    field=fiber(n)
    f=abs(u-.5)*2
    rib=abs(fract(f*4+.08*np.sin(h*8))*2-1)
    pat=np.sin(h*34+f*11+2*np.sin(f*17.5))
    ink=1-ss(.017,.043,abs(f-(.31*np.sin(np.pi*h)+.16+pat*.028)))
    detail=abs(fract((f+.009*np.sin(h*13.+f))*19)-.5)
    base=.74+.23*rib**.18+.06*pat+.19*rib**15+.065*detail
    shade=base[:,:,None]*(1+(rgb([.3,.46,.22])-1)*ink[:,:,None]*.37)
    rim=ss(.64,.98,h)
    shade*=1+rgb([.3,.85,.9])*rim[:,:,None]
    vein=1-ss(.002,.021,abs(f-.18*np.sin(np.pi*h)-.063-.003*np.sin(26*h)))
    fil=vein*.46+(1-ss(.003,.014,abs(f-.716-.125*np.sin(13*h))))*.73
    fil*=ss(.16,.42,h)*(1-ss(.83,.967,h))
    for layer in range(3):
        name='Silk'+str(layer)
        pig=a[name]['tint']*shade*field[:,:,None]
        pig=pig+(rgb([.94,.46,.13])-pig)*fil[:,:,None]
        light=(.34+.66*ss(.07,.69,h))*(.83+.17*ss(.18,.47,1.-f))
        pig*=light[:,:,None]
        # Transmitted candlelight. Emission is baked separately so the weave also responds to the viewing light.
        diffusion=np.exp(-((h-.67)/.397)**2)*(1-.64*f*f)
        heat=[rgb([.088,.018,.013]),rgb([.293,.064,.017]),rgb([.81,.294,.038])][layer]
        emission=pig*(.099+.061*layer)+heat*(diffusion*field)[:,:,None]+rgb([.146,.062,.004])*fil[:,:,None]
        output(name,pig)
        output(name+'Light',emission)
    for name in ('Paper','Wing','Vermilion'):
        x,y,_,s=a[name]['data']
        fraction=ss(.0,.57,h) if name!='Paper' else .87+.09*h
        tint=a[name]['tint']*field[:,:,None]*(.921+.079*fraction)[:,:,None]
        if x>0:
            d=np.hypot(u-x,(v-y)*s)
            ink=1-ss(.063,.068,d+.004*(field-.77))
            tint=tint+(rgb([.733,.011,.004])-tint)*ink[:,:,None]
        output(name,tint)
    # A warm peak at the wick, a small cool band at its base, and soft yellow in the core.
    u,v=coords(256);h=1-v
    hot=ss(.045,.29,h)*(1-ss(.3,.97,h))
    q=rgb([.123,.159,.449])+(rgb([1.,.245,.022])-rgb([.123,.159,.449]))*ss(.01,.21,h)[:,:,None]
    q=q+(rgb([1.,.94,.424])-q)*hot[:,:,None]
    output('Fire',np.repeat(q,256,axis=1))
    # Resolve the selected source wood as a warmer, denser stained grain.
    raw=np.array(Image.open(R/'assets/material/dark_wood_diff.jpg').resize((768,768)),dtype='f')/255
    output('Wood',a['Wood']['tint']*(.42+.81*(raw/np.mean(raw,axis=(0,1)))**1.287))
    for name in ('Silk0','Silk1','Silk2','Paper','Wing','Vermilion','Fire','Wood'):
        print(name,(T/(name+'.png')).stat().st_size)
if __name__=='__main__':cast()
