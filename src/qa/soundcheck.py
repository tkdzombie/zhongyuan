"""Measure delivered audio, including AAC/PCM channel order, gain, true peaks and sync against the printmaster."""
from pathlib import Path
import sys, tempfile, subprocess as sp, json, argparse, os, shutil
BASE=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(BASE/'src/score'))
from levels import SR,np,sf,sig,status,fmt,logamp
os.chdir(BASE)
D=BASE/'film'
S=D/'原声'
T=BASE/'cache/workshop'
E=BASE/'log/export'
E.mkdir(exist_ok=True,parents=True)
CODEC=BASE/'bin/ffmpeg' if (BASE/'bin/ffmpeg').exists() else shutil.which('ffmpeg')
MIX=[S/'一灯归-电影混音-立体声.wav',S/'一灯归-电影混音-5.1.wav']
CLIPS={
'4K': ('4K.mp4',480,0,MIX),
'Ears': ('耳机版-4K.mov',480,0,[S/'一灯归-耳机空间混音.wav']),
'HQ': ('ProRes-HQ.mov',480,0,MIX),
'HD': ('高清.mp4',480,0,MIX[:1]),
'60s': ('一分钟预告-4K.mp4',60,0,[S/'一灯归-预告混音.wav']),
'Share': ('一分钟预告-分享版.mp4',60,0,[S/'一灯归-预告混音.wav']),
'BTS': ('三维镜头分解.mp4',60,0,[S/'一灯归-镜头分解配乐.wav']),
'Vertical': ('动态海报-4K.mp4',15,0,[S/'一灯归-动态海报混音.wav']),
'Phone': ('动态海报-手机.mp4',15,0,[S/'一灯归-动态海报混音.wav']),
'Circle': ('两界同天-4K.mov',20,0,[S/'一灯归-两界同天.wav']),
'CircleHD': ('两界同天-高清.mp4',20,0,[S/'一灯归-两界同天.wav']),
'preflight': ('../test/teaser_preflight.mp4',50,0,[T/'trailer.wav'])}
for k in ('4K','HQ','HD'):
    ext=CLIPS[k][0].split('.')[-1]
    CLIPS['check_'+k]=(f'../cache/incoming/check_{k}.{ext}',16,388,CLIPS[k][3])

def match(x,y,pcm):
    # Exact channel correspondence over the entire programme and, for PCM, every single sample.
    g=np.zeros((3,x.shape[1]),dtype='d')
    maxima=np.zeros(x.shape[1],dtype='d')
    offsets=[]
    n=0
    for j in range(0,len(x),SR*2):
        a,b=x[j:j+SR*2].astype('d'),y[j:j+SR*2].astype('d')
        g[0]+=np.sum(a*a,axis=0);g[1]+=np.sum(b*b,axis=0);g[2]+=np.sum(a*b,axis=0)
        maxima=np.maximum(maxima,np.max(abs(a-b),axis=0))
        n+=int(np.count_nonzero(a-b))
        # Test a full frame plus a few AAC packets on each side of every 2s field.
        if len(a)>=SR and np.max(abs(a[:,0]))>.012:
            left=a[:,0]
            ref=b[4096:-4096,0]
            z=sig.correlate(left,ref,mode='valid',method='fft')
            offsets.append((j//SR,int(np.argmax(z)-4096)))
    corr=g[2]/np.sqrt(g[0]*g[1])
    gain=10.*np.log10(g[0]/g[1])
    noise=10.*np.log10(g[1]/np.maximum(1.e-16,g[0]-2*g[2]+g[1]))
    print('Channel correlation',corr.round(6),'gain in dB',gain.round(4),'SNR',noise.round(2),flush=True)
    print('Lags at',len(offsets),'windows',sorted(set(v for _,v in offsets)),'changed PCM values',n if pcm else 'lossy',flush=True)
    assert np.isfinite(corr).all() and np.min(corr)>.965
    assert abs(gain).max()<.45
    assert offsets and np.median([abs(b) for j,b in offsets])==0
    if pcm:assert n==0
    return dict(correlation=corr.tolist(),gain_db=gain.tolist(),maxima=maxima.tolist(),snr_db=None if pcm else noise.tolist(),offsets=offsets,pcm_changed=n if pcm else None)
def check(k):
    tail,d,s,mixes=CLIPS[k]
    f=(D/(tail if tail.startswith('..') else '中元·一灯归-'+tail)).resolve()
    result=[]
    assert f.is_file(),f
    for i,ref in enumerate(mixes):
        info=sf.info(ref);c=info.channels
        assert info.samplerate==SR
        print('TEST',k,'audio stream',i,ref.name,flush=True)
        with tempfile.TemporaryDirectory(dir=BASE/'cache') as folder:
            p=Path(folder)/'capture.f32'
            cmd=[CODEC,'-v','error','-nostdin','-xerror','-i',f,'-vn','-map',f'0:a:{i}','-c:a','pcm_f32le','-f','f32le',p]
            sp.run(cmd,check=True)
            nbytes=p.stat().st_size
            assert nbytes%(4*c)==0
            received=nbytes//(4*c);length=d*SR
            print('Expected samples',length,'received',received,'padding',received-length,flush=True)
            assert 0<=received-length<1024
            a=np.memmap(p,dtype='<f4',mode='r',shape=(length,c))
            assert np.isfinite(a).all()
            b,sr=sf.read(ref,start=s*SR,frames=length,dtype='float32',always_2d=True)
            assert len(b)==len(a) and sr==SR
            matched=match(a,b,f.suffix=='.mov')
            del b
            data,_=status(a,4)
            print(fmt(data),flush=True)
            assert max(data['peak'])<-.1
            result.append(dict(stream=i,channels=c,frames=length,extra=received-length,match=matched,levels=data))
            del a
    (E/(k+'.audio.json')).write_text(json.dumps(result,indent=1))
    print('PASSED',k,flush=True)
if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('clips',nargs='+',choices=CLIPS)
    for k in p.parse_args().clips:check(k)
