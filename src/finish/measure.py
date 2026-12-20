"""Per-frame compressed master verification. Runs on the system with the ProRes reels."""
from deliver import *
from statistics import mean
import math
from fractions import Fraction

def bitstream_check(source,master,count,mode):
    def fingerprints(inputs):
        cmd=[F,'-nostdin','-hide_banner','-loglevel','error','-xerror']+inputs+['-map','0:v:0','-c:v','copy','-bsf:v','prores_metadata=color_primaries=bt709:color_trc=bt709:colorspace=bt709','-f','framehash','-hash','sha256','-']
        data=sp.check_output(cmd,encoding='utf-8')
        tb=Fraction(re.search('#tb 0: ([0-9]+/[0-9]+)',data).group(1))
        out=[]
        for line in data.splitlines():
            if not line or line.startswith('#'):continue
            _,dts,pts,duration,size,sha=line.split(',')
            assert int(dts)==int(pts) and int(pts)*tb==Fraction(len(out),24)
            assert int(duration)*tb==Fraction(1,24)
            out.append((int(size),sha.strip()))
        assert len(out)==count
        return out
    print(stamp(),'Checking normalized ProRes payloads from source reels',flush=True)
    a=fingerprints(source)
    print(stamp(),'Checking combined ProRes picture',flush=True)
    b=fingerprints(['-i',master])
    errors=[i for i,(x,y) in enumerate(zip(a,b)) if x!=y]
    assert not errors,errors[:20]
    (LOG/(mode+'.hashes.tsv')).write_text('frame\tbytes\tsha256_normalized\n'+''.join(f'{i}\t{s}\t{h}\n' for i,(s,h) in enumerate(a)))
    print(stamp(),'Matched all',count,'ProRes samples individually',flush=True)
    return {'frames':len(a),'bytes':sum(x[0] for x in a),'discrepancies':len(errors)}

def quality(distorted,ref,hd,count,mode,shots,threads,vertical=False,wide=False):
    metr=LOG/mode
    metr.mkdir(exist_ok=True)
    dest=metr/'vmaf.json'
    model='vmaf_v0.6.1' if hd else 'vmaf_4k_v0.6.1'
    scale=('1080:1920:' if vertical else '1920:1080:' if wide else '1920:804:') if hd else ''
    transform=f'scale={scale}in_range=tv:out_range=tv:in_color_matrix=bt709:out_color_matrix=bt709:flags=lanczos+accurate_rnd+full_chroma_int,format='
    fmt='yuv420p' if hd else 'yuv420p10le'
    # Compare both at delivery raster size. Do not conflate downsampling with codec loss.
    filt='[0:v]settb=1/24,setpts=N,split=3[d1][d2][d3];'
    filt+=f'[1:v]{transform}{fmt},settb=1/24,setpts=N,split=3[r1][r2][r3];'
    filt+=f'[d1][r1]libvmaf=model=version={model}:n_threads={threads}:log_fmt=json:log_path={dest}[v];'
    filt+=f'[d2][r2]ssim=stats_file={metr}/ssim.txt[s];'
    filt+=f'[d3][r3]psnr=stats_file={metr}/psnr.txt[p]'
    cmd=[F,'-hide_banner','-nostdin','-xerror','-nostats','-progress',metr/'progress.txt','-threads','7','-i',distorted,'-threads','5','-i',ref,'-an','-filter_complex_threads','4','-filter_complex',filt,'-map','[v]','-map','[s]','-map','[p]','-f','null','-']
    print(stamp(),mode,'begin',model,flush=True)
    execute(cmd,metr/'run.log')
    js=json.loads(dest.read_text())
    for i,row in enumerate(js['frames']):assert row['frameNum']==i
    vm=[float(row['metrics']['vmaf']) for row in js['frames']]
    def parse(file,tag):
        out=[]
        for i,line in enumerate((metr/file).read_text().splitlines()):
            if not line:continue
            assert line.startswith('n:'+str(i+1)+' ')
            out.append(float(re.search(tag+':([^ ]+)',line).group(1)))
        return out
    ss=parse('ssim.txt','All');mse=parse('psnr.txt','mse_avg')
    assert len(vm)==len(ss)==len(mse)==count,(len(vm),len(ss),len(mse))
    def describe(x):
        y=sorted(x)
        return dict(mean=round(mean(y),5),p01=y[len(y)//100],p50=y[len(y)//2],low=min(y),worst=x.index(min(y)))
    def decibels(numbers):
        return round(10*math.log10((255. if hd else 1023.)**2/max(mean(numbers),.000001)),3)
    out={'model':model,'frames':count,'VMAF':describe(vm),'SSIM':describe(ss),'PSNR':decibels(mse)}
    print(stamp(),mode,out,flush=True)
    out['shots']=[]
    for r in shots:
        sl=slice(r['start'],r['start']+r['length'])
        out['shots'].append(dict(shot=r['shot'],worst=r['start']+vm[sl].index(min(vm[sl])),VMAF=round(mean(vm[sl]),4),low=min(vm[sl]),SSIM=round(mean(ss[sl]),6),PSNR=decibels(mse[sl])))
    return out

if __name__=='__main__':
    p=argparse.ArgumentParser()
    p.add_argument('edition',nargs='+',choices=['4K','HQ','HD','Vertical','Phone','Circle','CircleHD'])
    p.add_argument('--test',action='store_true')
    p.add_argument('--threads',type=int,default=13)
    a=p.parse_args()
    folder,base,count=(WORK,'check_',384) if a.test else (VIDEOS,'Yideng_',11520)
    shots=[dict(shot=f'T{i}',start=i*48,length=48) for i in range(8)] if a.test else PLAN['shots']
    source=folder/(base+'HQ.mov')
    for e in a.edition:
        stem=base+e
        if e in ('Vertical','Phone'):
            if a.test:p.error('The vertical take has a separate camera and reference.')
            reference=ROOT/'master/Yideng_Vertical_Flock.mov'
            spans=[dict(shot='P01',start=0,length=360)]
            stats=quality(folder/(stem+'.mp4'),reference,e=='Phone',360,stem,spans,a.threads,True)
        elif e in ('Circle','CircleHD'):
            if a.test:p.error('The loop uses a separate 16:9 master.')
            reference=ROOT/'master/Yideng_Circle.mov'
            spans=[dict(shot='R01',start=0,length=480)]
            film=folder/(stem+('.mov' if e=='Circle' else '.mp4'))
            stats=quality(film,reference,e=='CircleHD',480,stem,spans,a.threads,False,True)
        elif e=='HQ':
            stats=bitstream_check(footage(a.test),source,count,stem)
        else:
            stats=quality(folder/(stem+'.mp4'),source,e=='HD',count,stem,shots,a.threads)
        (LOG/(stem+'.quality.json')).write_text(json.dumps(stats,indent=1))
        print(stamp(),stem,'READY',flush=True)
