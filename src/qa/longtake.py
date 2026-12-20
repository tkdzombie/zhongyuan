"""Check the final two ratios against each other at every frame. The 16:9 sequence is circular."""
from pathlib import Path
import subprocess as sp, shutil, sys, os, json,argparse
import numpy as np, soundfile as sf
R=Path(__file__).resolve().parents[2]
FF=shutil.which('ffmpeg') or str(R/'bin/ffmpeg')
OUT=R/'log/export'
FILM=R/'film'
def decode(path,shape,n):
    w,h=shape
    cmd=[FF,'-hide_banner','-nostdin','-loglevel','error','-xerror','-threads','6','-filter_threads','3','-i',path,'-map','0:v:0',
         '-vf',f'scale={w}:{h}:in_range=tv:out_range=full:in_color_matrix=bt709:flags=area+accurate_rnd,format=gray','-c:v','rawvideo','-threads','2','-fps_mode','passthrough','-f','rawvideo','-']
    data=sp.check_output(cmd)
    assert len(data)==w*h*n,(len(data),w*h*n)
    return np.frombuffer(data,dtype='u1').reshape(n,h,w).astype(np.int16)
def movement(a,loop):
    d=np.abs(a-np.roll(a,1,axis=0)).mean(axis=(1,2))
    m=d if loop else d[1:]
    assert min(m)>.001 and a.mean(axis=(1,2)).min()>1.
    stats=dict(min=float(min(m)),median=float(np.median(m)),max=float(max(m)),at=int(np.argmax(d if loop else d[1:])+int(not loop)))
    if loop:
        before,after=d[-1],d[1]
        stats['join']=list(map(float,(before,d[0],after)))
        stats['ratio']=float(d[0]/((before+after)*.5))
        assert .64<stats['ratio']<1.51,stats
    return stats
def check(wide):
    hi,lo=(('两界同天-4K.mov','两界同天-高清.mp4') if wide else ('动态海报-4K.mp4','动态海报-手机.mp4'))
    n=480 if wide else 360
    pixels=(256,144) if wide else (144,256)
    pictures=[decode(FILM/('中元·一灯归-'+p),pixels,n) for p in (hi,lo)]
    a,b=pictures
    stats=dict(frames=n,hi=movement(a,wide),lo=movement(b,wide),width=pixels[0],height=pixels[1])
    change=np.abs(a-b).mean(axis=(1,2))
    previous=np.abs(a-np.roll(b,1,axis=0)).mean(axis=(1,2))
    following=np.abs(a-np.roll(b,-1,axis=0)).mean(axis=(1,2))
    drift=np.flatnonzero(change>.17+np.minimum(previous,following))
    stats['error']=[float(np.mean(change)),float(max(change)),int(np.argmax(change))]
    stats['moved']=drift.tolist()
    print(hi,stats,flush=True)
    assert not len(drift) and max(change)<2.2
    if wide:
        sound,sr=sf.read(FILM/'原声/一灯归-两界同天.wav')
        assert sr==48000 and sound.shape==(960000,2)
        near=np.concatenate((sound[-4800:],sound[:4800]))
        delta=abs(np.diff(near,axis=0)).max(axis=1)
        step=delta[4799]
        assert step<np.percentile(delta,99.97)
        stats['join_audio']=dict(step=step,rms=float(np.sqrt(np.mean(np.square(delta)))),maxstep=max(delta))
    (OUT/('circle-motion.json' if wide else 'portrait-motion.json')).write_text(json.dumps(stats,indent=2))
if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('test',nargs='+',choices=['portrait','circle'])
    for t in parser.parse_args().test:check(t=='circle')
