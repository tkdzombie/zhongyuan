"""Meter native 48 kHz stereo or interleaved L R C LFE Ls Rs with 400 ms gating and 100 ms hops."""
from atelier import *
import pyloudnorm as pyln

FILTERS=pyln.Meter(SR)._filters
def loud(sq):
    return -.691+10.*np.log10(np.maximum(1.e-17,sq))
def average(z,blocks=4):
    # This averages 100 ms energies. Handle near silence without cumulative round-off.
    return np.convolve(z,np.ones(blocks,dtype='d')/blocks,mode='valid')
def weighted(y):
    weights=[1.,1.] if y.shape[1]==2 else [1.,1.,1.,0.,1.41,1.41]
    z=np.zeros(len(y)//4800,'d')
    for j,w in enumerate(weights):
        if not w:continue
        k=np.ascontiguousarray(y[:len(z)*4800,j],dtype='d')
        for f in FILTERS.values():k=f.apply_filter(k)
        z+=(k*k).reshape(-1,4800).mean(axis=1)*w
    return z
def integrated(z):
    e=average(z,4); v=loud(e)
    z0=e[v>=-70.]
    if not len(z0):return -140.
    th=max(-70.,float(loud(z0.mean())-10))
    return float(loud(e[v>=th].mean()))
def lra(z):
    a=average(z,30)[::10];w=loud(a)
    if w.max()<-70:return 0.
    k=loud(a[w>=-70].mean())-20
    active=w[w>=max(-70.,k)]
    return np.percentile(active,95)-np.percentile(active,10)
def peak(y,over=4):
    maxima=np.zeros(y.shape[1],'f')
    for i in range(0,len(y),SR*5):
        j=min(len(y),i+SR*5)
        region=y[max(0,i-1024):j+1024]
        if over>1:region=soxr.resample(region,SR,SR*over,quality='VHQ')
        maxima=np.maximum(maxima,np.max(np.abs(region),axis=0))
    return logamp(maxima)
def status(x,over=1):
    z=weighted(x)
    m=loud(average(z,4))
    a=loud(average(z,30))
    tm=np.argmax(m)/10.
    data=dict(LUFS=integrated(z),LRA=float(lra(z)),maxM=float(m.max()),at=tm,maxS=float(a.max()),peak=peak(x,over).tolist())
    return data,z
def fmt(d):
    return f"{d['LUFS']:6.2f} LUFS  LRA {d['LRA']:5.1f}  max400 {d['maxM']:6.2f}@{d['at']:5.1f} max3 {d['maxS']:6.2f} pk {np.round(d['peak'],2)}"
def report(z):
    for i in range(0,len(z),400):
        a=z[i:i+400]
        print(f"{i/10:4.0f} {integrated(a):6.2f}",loud(a.reshape(-1,40).mean(axis=1)).round(1))
if __name__=='__main__':
    if len(sys.argv)>1:
        for path in sys.argv[1:]:
            x,sr=sf.read(path,dtype='float32',always_2d=True)
            assert sr==SR
            s,z=status(x,4);print(path,fmt(s))
            if len(z)%400==0:report(z)
    else:
        from listen import mix
        a='ABCDEFGHIJKL'
        m=mix(a,layers=['score'])
        s=mix(a,layers=['sound'])
        for label,x in [('score',m),('sound',s),('mix',m+s)]:
            st,z=status(x)
            print(label,fmt(st),flush=True);report(z)
            np.save('cache/mix/'+label+'.npy',z)
