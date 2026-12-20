"""Continuous free-field binaural rendering for the headphone version.
Angles here are camera-relative, positive to screen right and above the optical axis.
D1 HRIRs, Copyright 2018 the University of York. See assets/ears/NOTICE and LICENSE.
"""
import math, hashlib
from pathlib import Path
from functools import lru_cache
import h5py
import numpy as np
from scipy.fft import rfft,irfft
from scipy.signal import oaconvolve
from scipy.ndimage import gaussian_filter1d
R=Path(__file__).resolve().parents[2]
RATE=48000
H=128
N=512
T=110
RAMP=(np.sin(np.arange(2*H)*(math.pi/(H*2)))**2).astype('f')
FREQUENCY=(-2j*math.pi*np.arange(N//2+1)/N).astype('F')
# Small lookup for continuous time of arrival. Linear interpolation here limits
# phase-step error while keeping every source on one 48 kHz timeline.
PHASE=np.exp(FREQUENCY[None,:]*(np.arange(-19*64,38*64+2,dtype='f')[:,None]/64))
@lru_cache(maxsize=1)
def grid():
    p=R/'assets/ears/D1_48K_24bit_256tap_FIR_SOFA.sofa'
    with p.open('rb') as src:assert hashlib.file_digest(src,'sha256').hexdigest()=='e6c72a84dd947b5ef75438ab96a9c2a32ed10f033472b9c4c11a49aff00a8a31'
    with h5py.File(p,'r')as data:
        assert data['Data.SamplingRate'][0]==RATE and np.max(abs(data['Data.Delay'][:]))==0.
        assert data['ReceiverPosition'][0,1,0]>0
        pos=data['SourcePosition'][:]
        ir=data['Data.IR'][:].astype('f')
    assert ir.shape==(8802,2,256)
    elevations=np.unique(pos[:,1])
    mats=[]
    for a in elevations:
        keep=np.where((pos[:,1]==a)&(pos[:,0]%1==0))[0]
        if len(keep)==1:keep=np.repeat(keep,360)
        else:
            keep=keep[np.argsort(pos[keep,0])]
            assert np.array_equal(pos[keep,0],np.arange(360))
        mats.append(ir[keep])
    fft=rfft(np.stack(mats),n=N,axis=3)
    # Equalize the relative delay before interpolating between elevation rings.
    # Delay is fitted to the mid-band unwrapped phase, independently for each ear.
    phase=np.unwrap(np.angle(fft[:,:,:,:36]),axis=3)
    offsets=np.median(phase[:,:,:,16:36]/FREQUENCY.imag[16:36],axis=3)-T
    assert np.min(offsets)>-19 and np.max(offsets)<38
    aligned=fft*np.exp(-offsets[:,:,:,None]*FREQUENCY)
    # Restrict the smoothing to adjacent azimuth samples from the same ring.
    aligned=gaussian_filter1d(aligned,.64,axis=1,mode='wrap')
    offsets=gaussian_filter1d(offsets,.64,axis=1,mode='wrap')
    return elevations,aligned.astype('F'),offsets.astype('f')
def filters(right,up):
    levels,spectrum,delays=grid()
    az=np.mod(-np.asarray(right,dtype='d'),360.)
    el=np.clip(np.broadcast_to(up,az.shape),-90.,90.)
    lo=np.floor(az).astype('i')
    hi=np.searchsorted(levels,el,side='right').clip(1,len(levels)-1)
    offx=(az-lo).astype('f')[:,None];offy=((el-levels[hi-1])/(levels[hi]-levels[hi-1])).astype('f')[:,None]
    delay=np.zeros((len(az),2),'f')
    coeff=np.zeros((len(az),2,N//2+1),'F')
    for ring,tw in ((hi-1,1.-offy),(hi,offy)):
        for row,sw in ((lo%360,1.-offx),((lo+1)%360,offx)):
            w=tw*sw
            delay+=delays[ring,row]*w
            coeff+=spectrum[ring,row]*w[:,:,None]
    depth=(delay+19.)*64;idx=np.floor(depth).astype('i')
    r=(depth-idx).astype('f')[:,:,None]
    return coeff*((1-r)*PHASE[idx]+r*PHASE[idx+1])
@lru_cache(maxsize=800)
def kernel(right,up):
    raw=irfft(filters([right],[up])[0],n=N,axis=1)
    return np.ascontiguousarray(raw[:,:256])
def still(x,right,up=0.):
    ir=kernel(float(right),float(up))
    return np.stack([oaconvolve(x,h)[T:T+len(x)] for h in ir],axis=1)
def direction_times(n):
    return np.minimum(np.arange(0,n+H,H,dtype=np.float64),n-1)/max(1,n-1)
def move(x,right,up,force=False):
    az,el=np.broadcast_arrays(right,up)
    if az.ndim==0 or (not force and np.ptp(az)<.005 and np.ptp(el)<.005):
        return still(x,az.flat[0],el.flat[0])
    # Overlap-add. At every input sample adjacent Hann windows add to one.
    # Each 256-sample window is linearly convolved with a new pair of 256-tap FIRs.
    n=len(x)
    blocks=np.lib.stride_tricks.sliding_window_view(np.pad(x,(H,H*2-1)),H*2)[::H]
    assert len(az)==len(blocks),(len(az),len(blocks),n)
    out=np.zeros((2,len(blocks)*H+N+H),'f')
    for i in range(0,len(az),256):
        span=slice(i,i+256)
        frames=rfft(blocks[span]*RAMP,n=N)
        # The alignment phase can create small cyclic tails at the edge of the
        # FFT. Constrain the filters to the source length before multiplication.
        kernel_time=irfft(filters(az[span],el[span]),n=N)[:,:,:256]
        y=irfft(frames[:,None,:]*rfft(kernel_time,n=N),n=N)
        for j in range(4):
            a=(i+j)*H
            out[:,a:a+len(y)*H]+=y[:,:,j*H:(j+1)*H].transpose(1,0,2).reshape(2,-1)
    return out[:,H+T:H+T+n].T.copy()
def validate():
    rng=np.random.default_rng(2813)
    for length in [120,127,128,129,256,257,273,48005,96000]:
        x=rng.normal(0,.14,size=length).astype('f')
        t=direction_times(length)
        a=still(x,31,15)
        b=move(x,t*0.+31,15.,force=True)
        assert len(a)==len(b)==length
        assert np.max(abs(a-b))<.000002,(length,abs(a-b).max())
    for angle in (-90,-30,0,30,90):
        h=kernel(angle,0.)
        phase=np.angle(rfft(h,n=N))
        delta=np.median(np.unwrap(phase,axis=1)[:,16:36]/FREQUENCY.imag[16:36],axis=1)
        rms=np.sqrt(np.sum(h*h,axis=1))
        print(angle,'L/R delay',delta,'L/R energy',rms,flush=True)
        if angle:assert (delta[0]-delta[1])*angle>0 and (rms[1]-rms[0])*angle>0
    for a in (-180,-90,-30,0,30,90,180):
        assert np.allclose(kernel(a,0),kernel(a-360,0))
    print('Timed convolution OK',flush=True)
if __name__=='__main__':validate()
