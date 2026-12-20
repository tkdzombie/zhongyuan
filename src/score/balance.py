from levels import *
from listen import mix
def tones(x):
    z=0
    start=np.zeros(4097)
    w=np.hanning(8192).astype('f')[None,:,None]
    for j in range(0,len(x)-8192,8192*70):
        raw=x[j:j+8192*70]
        n=len(raw)//8192
        if not n:continue
        raw=raw[:n*8192].reshape(n,8192,-1)
        start+=np.sum(abs(rfft(raw*w,axis=1))**2,axis=(0,2))
        z+=n*raw.shape[2]
    hz_=np.arange(4097)/8192*SR
    start*=2./(z*8192*np.sum(w**2))
    edges=[.0,23,38,65,95,149,251,503,1004,2014,4031,8077,13016,20000]
    power=np.histogram(hz_,edges,weights=start)[0]
    a,b=x[:,0],x[:,1]
    return (logamp(np.sqrt(power)).round(1),float((a*b).mean()/(rms(a)*rms(b))))
if __name__=='__main__':
    from sys import argv
    if len(argv)==1:x=mix('ABCDEFGHIJKL')
    else:x,sr=sf.read(argv[1],dtype='float32')
    for i in range(len(x)//(SR*40)):
        a=x[SR*40*i:SR*40*(i+1)]
        p,rho=tones(a)
        print(chr(65+i),p.round().astype(int),round(rho,3),logamp(np.sqrt(np.mean(a*a,axis=0))).round(2))
    print('ALL',tones(x))
