"""A 48 kHz floating-point scoring stage. One cue is 40 s of picture with handles.
All generators anchor against one timebase. There are exactly 2000 samples per film frame.
"""
from pathlib import Path
from functools import lru_cache
from collections import namedtuple
import os,sys,math,json,time
import numpy as np
import scipy.signal as sig
from scipy.fft import rfft,irfft,next_fast_len
import soundfile as sf
import soxr
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from timeline import BPM,TITLES,S
from prepare import midi,hz,ROOT,META

SR=48000
FRAME=2000
HANDLE=6.
TAIL=18.
CACHE=Path('cache/score')
CACHE.mkdir(exist_ok=True,parents=True)
PI=np.pi
TAU=2*PI
F=np.float32
def count(t):return int(round(t*SR))
def sec(t):return np.arange(count(t),dtype='f')/SR
def logamp(a):return 20*np.log10(np.maximum(a,1e-12))
def db(g):return 10**(g*.05)
def rms(x):return np.sqrt(np.mean(x*x)+1.e-19)
def sat(x):return np.clip(x,0.,1.)
def smooth(x):
    y=sat(x)
    return y*y*(3.-2.*y)
def fade(x,a=.002,r=.05):
    # Half-cosine fade, in place
    n,m=min(len(x),count(a)),min(len(x),count(r))
    if n:x[:n]*=(.5-.5*np.cos(np.linspace(0,PI,n,dtype='f'))).reshape((-1,)+(1,)*(x.ndim-1))
    if m:x[-m:]*=(.5+.5*np.cos(np.linspace(0,PI,m,dtype='f'))).reshape((-1,)+(1,)*(x.ndim-1))
    return x
def curve(t,points):
    if isinstance(points,dict):points=list(sorted(points.items()))
    p,q=zip(*points)
    return np.interp(t,p,q).astype('f')
def changed(t,rng,rate=5):
    n=max(2,int(np.ceil(t[-1]*rate))+2)
    return np.interp(t,np.arange(n)/rate,rng.normal(size=n)).astype('f')
def osc(freq):
    return np.sin(np.remainder(np.cumsum(freq,dtype=np.float64)*(TAU/SR),TAU).astype('f'))
def scale(x,mode='avg',per=.048):
    # mode 'hit' returns the RMS level of the loudest 40 ms, 'avg' the sustained level
    if not len(x):return 1.
    if mode=='peak':return np.max(abs(x))
    if mode=='rms':return rms(x)
    d=min(len(x),count(per*.25));v=(x[:len(x)//d*d].reshape(len(x)//d,-1)**2).mean(1)
    if len(v)>4:v=np.convolve(v,[.25]*4,mode='valid')
    if mode=='hit':return max(np.max(v),1.e-14)**.5
    peak=np.max(v)
    return max(peak*.05,np.percentile(v[v>peak*.012],85) if peak>1e-12 else 1)**.5
def unit(x,mode='avg'):return x/max(1.e-8,scale(x,mode))
@lru_cache(None)
def filt_k(freq,kind,n):
    return sig.butter(n,freq,btype=kind,fs=SR,output='sos')
def filt(x,hp=None,lp=None,n=2):
    if hp is not None and hp>=5:x=sig.sosfilt(filt_k(round(hp,1),'highpass',n),x,axis=0)
    if lp is not None and lp<22600:x=sig.sosfilt(filt_k(round(lp,1),'lowpass',n),x,axis=0)
    return np.asarray(x,dtype='f')
def band(x,f,q,gain=1):
    b,a=sig.iirpeak(f,q,fs=SR)
    return sig.lfilter(b,a,x,axis=0).astype('f')*gain
def stereo(x):
    if x.ndim==1:return np.repeat(x[:,None],2,axis=1)
    if x.shape[1]==1:return np.repeat(x,2,axis=1)
    return x
def pan2(x,p,w):
    if x.ndim>1 and x.shape[1]==2:
        m=(x[:,0]+x[:,1])*.5
        s=(x[:,0]-x[:,1])*(.5*w)
        l,r=m+s,m-s
    else:l=r=x.reshape(-1)
    a=(np.clip(p,-1,1)+1)*(PI*.25)
    return np.stack([l*np.cos(a),r*np.sin(a)],1).astype('f')
def pitch(x,amount=1,sr=SR):
    if abs(amount*sr-SR)<.01:return x.copy()
    return soxr.resample(x,sr*float(amount),SR,quality='HQ')
def warp(x,p,speed=1):
    # p in cents, evaluated in seconds. The static part of a transposition is done in soxr first.
    t=np.arange(len(x))/SR
    f=p(t) if callable(p) else curve(t,p)
    index=np.cumsum(np.exp2(f/1200)*speed,dtype='d')
    if index[-1]>len(x):index=index[:np.searchsorted(index,len(x)-1)]
    j=index.astype('i');u=(index-j).astype('f');ix=np.clip(j,1,len(x)-3)
    if x.ndim==2:u=u[:,None]
    a,b,c,d=x[ix-1],x[ix],x[ix+1],x[ix+2]
    return b+.5*u*(c-a+u*(2*a-5*b+4*c-d+u*(3*(b-c)+d-a)))
def paste(y,x,start):
    i=max(0,-start);k=max(0,start);n=min(len(x)-i,len(y)-k)
    if n<=0:return
    y[k:k+n]+=x[i:i+n]
def envpoints(n,points):return curve(np.arange(n,dtype='f')/SR,points)
def stereo_noise(rng,d,hp=0,lp=18000):
    return filt(rng.standard_normal((count(d),2),dtype='f'),hp,lp)
def spreadnoise(rng,d,hp=0,lp=18000,width=.72):
    x=stereo_noise(rng,d,hp,lp)
    x0=x.mean(axis=1)
    return x*width+x0[:,None]*(1-width)
def delay(x,dt,feedback=.0,n=1):
    result=x.copy()
    for k in range(n):paste(result,x*feedback**(k+1),count(dt*(k+1)))
    return result
class Stage:
    def __init__(self,index,layer='score',suffix='',seed=770302):
        self.ind=index;self.name=chr(65+index);self.layer=layer;self.suffix=suffix
        self.b=60/BPM[index];self.bars=40/self.b
        self.seed=seed+index*811+(0 if layer=='score' else 10103)
        self.r=np.random.default_rng(self.seed)
        self.length=count(HANDLE+40+TAIL)
        self.dry=np.zeros((self.length,2),'f')
        self.sends=[np.zeros_like(self.dry) for _ in range(3)]
        self.ticks=[];self.tmark=time.perf_counter()
    def at(self,beat):return beat*self.b+HANDLE
    def mark(self,b,note):
        self.ticks.append([round(b,4),round(40*self.ind+b*self.b,6),note])
    def place(self,b,x,g,pan=0.,room=0.,hall=.33,void=0.,dt=0.,width=.86,mode='avg',shape=1.,early=None,far=0.,voice=None):
        if x is None or len(x)<5 or g<=-160:return
        i=count(self.at(b)+dt)
        if mode is not None:x=x/max(1.e-8,scale(x,mode))
        if isinstance(pan,(tuple,list,dict)):
            pan=curve(np.linspace(0,1,len(x),dtype='f'),pan if isinstance(pan,dict) or isinstance(pan[0],(tuple,list)) else list(zip(np.linspace(0,1,len(pan)),pan)))
        if callable(pan):pan=pan(np.linspace(0,1,len(x),dtype='f'))
        x=pan2(x,pan,width)
        if isinstance(shape,(list,dict,tuple)):
            shape=curve(np.linspace(0,1,len(x),dtype='f'),shape if isinstance(shape,dict) or isinstance(shape[0],(tuple,list)) else list(zip(np.linspace(0,1,len(shape)),shape)))
        if isinstance(shape,np.ndarray):x*=shape[:len(x),None]
        else:x*=shape
        x*=db(g)
        if getattr(self,'route',None):self.route(voice or ('detail',),b,i,x,pan,far,early)
        paste(self.dry,x*(1.-far),i)
        if early is not None:
            # A discrete flutter return (reversed in the stereo field).
            off,mix=early;paste(self.dry,x[:,::-1]*mix,i+count(off))
        for j,a in enumerate((room,hall,void)):
            if a>0.:paste(self.sends[j],x*a,i)
    def stem(self):return CACHE/(self.layer+'_'+self.name+self.suffix)
    def render(self,monitor=True,cache_sends=False):
        start=round(time.perf_counter()-self.tmark,2)
        total=np.zeros_like(self.dry)
        for j,y in enumerate(self.sends):
            if y.any():total+=reverb(y,j)
        base=str(self.stem())
        if cache_sends:
            for j,y in enumerate(self.sends):
                sf.write(base+f'.send{j}.wav',y,SR,'FLOAT')
        sf.write(base+'.direct.wav',self.dry,SR,'FLOAT')
        sf.write(base+'.space.wav',total,SR,'FLOAT')
        total+=self.dry
        if monitor:
            z=total[count(HANDLE):count(HANDLE+47)]
            sf.write(base+'.wav',z*(.94/np.max(np.abs(z))),SR,'PCM_24')
        if self.ticks:Path(base+'.json').write_text(json.dumps(sorted(self.ticks),ensure_ascii=False,indent=1))
        print(self.name,self.layer,'CPU wall',start,'+',round(time.perf_counter()-self.tmark-start,2),'rms (4s blocks)',logamp(np.sqrt(np.mean(total[count(HANDLE):count(HANDLE+40)].reshape(10,-1)**2,1))).round(1),'peak',round(float(logamp(abs(total).max())),1),flush=True)
        return total
@lru_cache(None)
def impulse(j,room_id=0):
    # Predelay, 60dB decay, ER ratio. Non-parallel apertures with three-band diffuse tails.
    pre,T,early,air=[(.009,.86,.69,.45),(.026,2.85,.46,.42),(.063,6.68,.25,.28)][j]
    d=T*1.18;L=count(d)
    rng=np.random.default_rng(4023+39*j+991*room_id)
    # Two independent late fields and two cross paths with a narrower low band.
    ir=np.zeros((2,2,L),dtype='f')
    for a in range(2):
        for b in range(2):
            t=sec(d)-pre
            t0=t-rng.uniform(.001,.007)
            same=a==b
            r=np.zeros_like(t)
            # Exponential increase in discrete reflection density
            for k in range(13):
                i=count(pre+(.004 if same else .011)+(.009+.014*j)*k*.76+rng.uniform(.0001,.009))
                r[i]=rng.choice([-1.,1.])/(1+k*.22)
            r=filt(r,115,[11200,9300,5400][j])
            pulse=rng.standard_normal(L,dtype='f')
            env=smooth(t0/(.029+.012*j))
            live=np.maximum(t0,0)
            low=filt(pulse,75,510)*np.exp(-6.91*live/(T*1.13))
            mid=filt(pulse,510,3400)*np.exp(-6.91*live/T)
            high=filt(pulse,3400,[12700,10600,7700][j])*np.exp(-6.91*live/(T*air))
            tail=(low*1.07+mid+high*.87)*env
            ix=r/np.linalg.norm(r)*early+tail/np.linalg.norm(tail)*np.sqrt(1.-early**2)
            ir[a,b]=ix*(.837 if same else .546)
    return ir
def reverb(x,j=1,room_id=0):
    # Convolution with stereo image retained in early reflections. Filter low-frequency buildup.
    ir=impulse(j,room_id)
    x=filt(x,[94,119,143][j],[12600,10200,7800][j])
    y=np.zeros_like(x)
    for a in range(2):
        for b in range(2):
            y[:,b]+=sig.oaconvolve(x[:,a],ir[a,b])[:len(x)]
    return filt(y,[84,102,131][j],[12100,9750,7250][j])
