"""Measure every recorded take instead of assuming sample maps use the same octave convention."""
from pathlib import Path
import numpy as np
import soundfile as sf
from collections import defaultdict
from scipy.signal import sosfilt,butter
from scipy.fft import rfft,next_fast_len
import re,json
from concurrent.futures import ThreadPoolExecutor

ROOT=Path('assets/score')
META=Path('cache/score/orchestra.json')
def midi(k):
    if isinstance(k,(int,np.integer,float,np.floating)):return k
    m=re.fullmatch(r'([a-gA-G])([sb#]?)(-?\d)',k)
    if m is None:raise ValueError(k)
    return (int(m[3])+1)*12+'C D EF G A B'.index(m[1].upper())+{'s':1,'#':1,'b':-1,'':0}[m[2]]
def hz(p):return 440*2**((midi(p)-69)/12)
def which(p):
    section=str(p.parent.relative_to(ROOT)).lower()
    k=section.split('/')[-1]
    cat=section.split('/')[-2] if '/' in section else None
    core={'f horn':'hn','tenor trombone':'tb','trumpet':'tp','tuba':'tu','bassoon':'bs','flute':'fl','oboe':'ob','cello section':'vc','viola section':'va','violin section':'vn','solo contrabass':'cb'}
    if cat in core:
        j=core[cat]
        art={'stac':'.','sus':'','susvib':'','trem':'~','susnv':'','spic':'.','pizzt':'p','pizz':'p','vib':'v','expvib':'x'}[k]
        if k=='susvib' and j in ['fl','tp','cb']:art='v'
        return j+art,12
    if cat=='samples':return {'sus':'hu','stac':'hu.','st':'huv'}[k],-12
    if k in ['glock','upright nr1','harp']:return {'glock':'gl','upright nr1':'pf','harp':'hp'}[k],12 if k=='glock' else 0
    return 'perc',0

def detect(y,sr,f,first,peak,short):
    # Average a harmonic comb on overlapping Hann windows. Work close to the nominal pitch.
    length=min(len(y),round(sr*max(.14 if short else .31,12/f)))
    if length<500:return 0.,0.
    t0=max(0,min(len(y)-length,peak-length//2 if short else first+int(.062*sr)))
    t1=min(len(y)-length,t0+int(sr*1.3))
    frames=np.array([y[t:t+length] for t in np.linspace(t0,t1,1 if short else 5).astype(int)])
    spec=np.mean(abs(rfft(frames*np.hanning(length).astype('f'),n=next_fast_len(length*5))),axis=0)
    pitch=np.linspace(-95,95,191)
    H=np.arange(1,min(17,round(11000/f)+1))
    bins=f*2**(pitch[:,None]/1200)*H[None,:]*(len(spec)-1)*2/sr
    corr=np.interp(bins,np.arange(len(spec)),spec)
    score=(corr**1.25*H**-.45).sum(axis=1)
    at=score.argmax()
    pow=score[max(0,at-6):at+7]**2
    cents=np.average(pitch[max(0,at-6):at+7],weights=pow+1e-20)
    return round(float(cents),2),round(float(score.max()/(np.median(score)+1e-10)),2)
def take(p):
    inst,off=which(p)
    note=None
    if inst!='perc':
        m=re.search(r'_([A-Ga-g](?:#|b)?\d)(?:_|\.)',p.name);note=midi(m[1])+off
    match=re.search(r'_v(\d)',p.name)
    vel=int(match[1]) if match else 1
    x,sr=sf.read(p,dtype='float32',always_2d=True)
    x=sosfilt(butter(2,25,'highpass',output='sos',fs=sr).astype('f'),x,axis=0)
    n=len(x);N=round(sr*.004);l=n//N
    e=np.sqrt((x[:l*N].reshape(l,-1)**2).mean(axis=1)+1e-18)
    a=np.max(e)
    start=np.argmax(e>a*.034)
    peak=np.argmax(e)
    onset=np.argmax(e>a*.36)
    last=len(e)-np.argmax(e[::-1]>a*.029)
    # Nominal loudness of a sounding note. Short accents share one 40-ms standard.
    squ=e**2
    active=np.convolve(squ,np.ones(11)/11,mode='same')
    short=inst.endswith('.') or inst in ['gl','pf','hp','vnp','vcp','perc']
    amp=max(active.max()**.5*.19,np.percentile(np.sqrt(active[active>active.max()*.019]),88 if not short else 97)) if a>1e-6 else 1
    pitch,reliability=detect(x.mean(axis=1),sr,hz(note),start*N,peak*N,short) if note is not None else (0,0)
    return [inst,note,vel,pitch,reliability,round(float(amp),8),round(float(start*N/sr),4),round(float(onset*N/sr),4),round(float(peak*N/sr),4),round(float(last*N/sr),4),round(n/sr,4),sr,str(p.relative_to(ROOT))]
def run():
    META.parent.mkdir(exist_ok=True,parents=True)
    with ThreadPoolExecutor(max_workers=4) as pool:out=list(pool.map(take,sorted(ROOT.rglob('*.wav'))))
    print(len(out),'takes')
    META.write_text(json.dumps(out,indent=0))
    for a in out:
        if a[0]!='perc' and (abs(a[3])>25 or a[5]<.0001 or a[6]>.32):print(*a[:11],a[-1])
if __name__=='__main__':run()
