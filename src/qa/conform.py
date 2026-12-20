"""Decode full picture and match all frames against separately transferred reel references.
Both sides measured using the same continuous, lowpass luma transform, no playback gamma correction.
"""
from pathlib import Path
import numpy as np
import subprocess as sp
import argparse,sys,time,json
BASE=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(BASE/'src/workshop'))
from teaser import PLAN,edit
ff=str(BASE/'bin/ffmpeg')
w,h=192,80
folder=BASE/'cache/conform'
folder.mkdir(exist_ok=True,parents=True)
def reader(path,speed=True):
    cmd=[ff,'-loglevel','error','-nostdin','-xerror','-threads','5','-filter_threads','3']
    if speed:cmd+=['-hwaccel','videotoolbox']
    cmd+=['-i',str(path),'-map','0:v:0','-vf',f'scale={w}:{h}:in_color_matrix=bt709:in_range=tv:out_range=full:flags=area+accurate_rnd,format=gray','-c:v','rawvideo','-threads','2','-fps_mode','passthrough','-f','rawvideo','-']
    return sp.Popen(cmd,stdout=sp.PIPE)
def ref(reel):
    src=BASE/'test'/(reel+'.mp4')
    p=folder/(reel+'.y8')
    if not p.is_file() or p.stat().st_mtime<src.stat().st_mtime or p.stat().st_size!=960*w*h:
        proc=reader(src,False);y=proc.stdout.read();assert not proc.wait()
        assert len(y)==w*h*960
        p.write_bytes(y)
    return np.memmap(p,dtype='u1',shape=(960,h,w),mode='r')
def reference(rows,end):
    bank={}
    for row in rows:
        p=row.get('src',row.get('start'))
        reel=PLAN['reels'][p//960]
        if reel not in bank:bank[reel]=ref(reel)
    result=np.empty((end,h,w),'u1')
    for row in rows:
        p=row.get('src',row.get('start'));f=row.get('frame',row.get('start'));n=row['length']
        reel=PLAN['reels'][p//960]
        result[f:f+n]=bank[reel][p%960:p%960+n]
    return result
def main(path,mode,software=False):
    t=time.perf_counter()
    if mode=='full':rows=PLAN['shots']
    else:rows=[z for z in edit() if mode=='teaser' or z['beat']<80]
    end=sum(r['length'] for r in rows)
    target=reference(rows,end)
    print('Ready',len(rows),'cuts, expected',end,'frames',flush=True)
    data=[];n=0
    proc=reader(path,not software)
    previous=None
    for row in rows:
        key=row['shot'];n0=n;score=[]
        for _ in range(row['length']):
            packet=proc.stdout.read(w*h)
            if len(packet)!=w*h:raise RuntimeError(('decode',n))
            image=np.frombuffer(packet,dtype='u1').reshape(h,w).astype(np.int16)
            diff=np.abs(image-target[n])
            prev_dist=float(abs(image-target[max(0,n-1)]).mean())
            next_dist=float(abs(image-target[min(n+1,end-1)]).mean())
            dist=float(diff.mean());source=float(target[n].mean())
            delta=float(abs(previous-image).mean()) if n>0 else 0.
            previous=image
            exclude=mode!='full' and (n<10 or n>=end-24)
            data.append((n,key,np.round(dist,5),np.round(prev_dist,5),np.round(next_dist,5),np.round(image.mean(),3),np.round(source,3),np.round(delta,5),int(exclude)))
            n+=1
    assert not proc.stdout.read() and not proc.wait() and n==end
    header='n shot mean_abs previous following y reference_y change excluded'
    dest=BASE/'log'/(path.stem+'.conform.tsv')
    dest.write_text(header.replace(' ','\t')+'\n'+'\n'.join('\t'.join(map(str,v))for v in data)+'\n')
    good=[v for v in data if not v[-1]]
    err=[a[2] for a in good]
    flagged=[v for v in good if v[2]>min(v[3],v[4])+.22 or v[2]>2.45]
    stalled=[v[0] for v in good if v[0]>0 and v[7]==0. and v[5]>8.]
    print('Total',n,'frames, mean abs luma difference',round(float(np.mean(err)),5),'99.9%',round(float(np.quantile(err,.999)),5),'max',round(float(np.max(err)),5),flush=True)
    print('Flagged',len(flagged),'ambiguous/repeated',len(stalled),stalled[:25],flush=True)
    print('elapsed',round(time.perf_counter()-t,1),'seconds')
    if flagged:
        for v in flagged[:10]:print(v)
        raise RuntimeError('conform exceptions')
    print('VERIFIED',path.name,flush=True)
if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('movie',type=Path)
    parser.add_argument('--mode',choices=['full','teaser','preflight'],default='full')
    parser.add_argument('--cpu',action='store_true')
    args=parser.parse_args()
    main(args.movie,args.mode,args.cpu)
