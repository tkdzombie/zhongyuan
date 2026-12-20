"""Decode and register all frames of the Scope package against the six-channel ProRes source."""
from package import *
from statistics import mean
def decode(path,count,xyz,prefix):
    dest=WORK/(prefix+('-xyz.rgb' if xyz else '-709.rgb'))
    if dest.exists() and dest.stat().st_size==count*160*67*3 and dest.stat().st_mtime>path.stat().st_mtime:return dest
    temp=dest.with_suffix('.partial')
    pix='xyz12le' if xyz else 'yuv422p10le'
    cmd=[FF,'-xerror','-loglevel','error','-nostdin','-nostats','-threads',str(12 if xyz else 6),'-filter_threads','2','-i',str(path),'-map','0:v:0','-an','-sn','-c:v','rawvideo','-threads','2','-pix_fmt',pix,'-fps_mode','passthrough','-f','rawvideo','-']
    target=[binpath,'xyz' if xyz else 'source',str(count),str(temp),str(WORK/(prefix+'-'))]
    then=time.monotonic()
    p=sp.Popen(cmd,stdout=sp.PIPE)
    q=sp.Popen(target,stdin=p.stdout)
    p.stdout.close()
    b=q.wait();a=p.wait()
    if a or b:raise RuntimeError((a,b,path))
    print(pix,round(time.monotonic()-then,2),'s',flush=True)
    assert temp.stat().st_size==count*160*67*3
    temp.replace(dest);return dest
if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('--trial',action='store_true')
    parser.add_argument('--input',type=Path)
    args=parser.parse_args()
    base='trial' if args.trial else 'scope'
    frames=192 if args.trial else 11520
    package=WORK/'trial' if args.trial else ROOT/'delivery/DCP'
    src=next(package.glob('YiDengGui_*/j2c*.mxf'))
    ref=args.input or (WORK/'sample.mov' if args.trial else ROOT/'film/中元·一灯归-ProRes-HQ.mov')
    assert probe(src)[0]['pix_fmt']=='xyz12le'
    assert probe(ref)[0]['pix_fmt']=='yuv422p10le'
    WORK.mkdir(parents=True,exist_ok=True);LOG.mkdir(parents=True,exist_ok=True)
    binpath=WORK/'review'
    sp.run(['clang++','-std=c++20','-O3','-ffast-math','src/theatre/review.cpp','-o',binpath],check=True)
    t=time.monotonic()
    original=decode(ref,frames,False,base)
    projection=decode(src,frames,True,base)
    log=LOG/(base+'-pixels.tsv')
    with log.open('wb') as f:sp.run([binpath,'compare',str(frames),original,projection],check=True,stdout=f)
    table=[list(map(float,row.split()))for row in log.read_text().splitlines()]
    assert len(table)==frames
    errors=[r[1] for r in table]
    drift=[int(i) for i,x,a,b,*bias in table if 0<i<frames-1 and x>min(a,b)+.25]
    check=dict(frames=frames,method='160 x 67 RGB, 36 samples per cell, scale 0 to 255',average=round(mean(errors),6),
        at_max=errors.index(max(errors)),maximum=max(errors),p99=sorted(errors)[int(frames*.99)],channel_bias=[round(mean(row[j]for row in table),5)for j in (4,5,6)],suspect=drift)
    print(base,check,'time',round(time.monotonic()-t,2),flush=True)
    (LOG/(base+'-color.json')).write_text(json.dumps(check,indent=2))
    assert mean(errors)<2.1 and max(errors)<5.5 and not drift
    for ppm in sorted(WORK.glob(base+'-*.ppm')):
        sp.run([FF,'-hide_banner','-v','error','-y','-i',ppm,'-frames:v','1','-q:v','1',LOG/(ppm.stem+'.jpg')],check=True)
