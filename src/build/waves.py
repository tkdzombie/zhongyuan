"""Wind-directed capillary wave spectrum on a periodic 40 m patch."""
import numpy as np
from pathlib import Path
from scipy.fft import fftfreq,ifft2
rng=np.random.default_rng(251)
n=1024
x,y=np.meshgrid(fftfreq(n,40/n)*np.pi*2,fftfreq(n,40/n)*np.pi*2)
k=np.maximum(.001,np.hypot(x,y))
spectrum=np.exp(-1/(k*.63)**2)*np.exp(-(k*.025)**2)/k**4
spectrum*=.05+.95*((x*.39+y*.92)/k)**2
phase=rng.normal(size=k.shape)+1j*rng.normal(size=k.shape)
p=np.sqrt(spectrum)*phase
grad=np.stack([ifft2(1j*q*p).real for q in [x,y]],axis=-1)
grad*=.068/grad.std()
np.round(np.clip(grad,-1,1)*32767).astype('i2').tofile(Path('assets/geo/waves.bin'))
