"""Make contact strips at the exact registration of the three passes."""
from design import *
from passes import *
from pathlib import Path
import subprocess as sp
sys.path.insert(0,str(ROOT/'src/finish'))
from reels import REELS
def final(j):
    reel=REELS[CARDS[j][0]//960]
    f=ROOT/'test'/(reel+'.mp4')
    if f.exists():return f
    return ROOT/'test'/(reel[3:].upper()+'.mp4')
def proof(j,n):
    a=[]
    for p in [clip(j,3),clip(j,4),final(j)]:
        f=n+(CARDS[j][0]%960 if p==final(j) else 0)
        tr=f'scale={W}:{H}:in_color_matrix=bt709:in_range=tv:out_range=full:flags=lanczos+accurate_rnd,' if p.suffix=='.mp4' else ''
        b=sp.check_output([str(ROOT/'bin/ffmpeg'),'-loglevel','error','-threads','3','-ss',str(f/24),'-i',str(p),'-frames:v','1','-vf',tr+'format=rgb24','-f','rawvideo','-'])
        a.append(np.frombuffer(b,dtype='uint8').reshape(H,W,3))
    t=render(j,n,*a)
    return Image.fromarray(t)
if __name__=='__main__':
    for p in sys.argv[1:]:
        j,n=map(int,p.split('.'))
        proof(j-1,n).save('test/process_'+p.replace('.','')+'.png',compress_level=2)
