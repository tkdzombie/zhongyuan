"""Rebuild a release from its instruments, scores and cue sheets, with an empty audio cache."""
from pathlib import Path
import tempfile,hashlib,subprocess,sys,shutil,json,time,argparse
import numpy as np
import soundfile as sf
R=Path(__file__).resolve().parents[2]
def digest(p):
    with p.open('rb')as f:return hashlib.file_digest(f,'sha256').hexdigest()
def diff(a,b,seconds):
    n,peak=0,0;total=0
    with sf.SoundFile(str(a)) as f,sf.SoundFile(str(b)) as g:
        assert f.samplerate==g.samplerate==48000 and f.frames==g.frames==48000*seconds
        assert f.subtype==g.subtype=='PCM_24' and f.channels==g.channels
        for x,y in zip(f.blocks(blocksize=48000,dtype='int32'),g.blocks(blocksize=48000,dtype='int32')):
            d=(x.astype('i8')-y)>>8
            n+=int(np.count_nonzero(d))
            peak=max(peak,int(np.max(np.abs(d))))
            total+=int(x.size)
        return dict(samples=total,changed=n,max_step=peak)
def main():
    parser=argparse.ArgumentParser()
    choice=parser.add_mutually_exclusive_group()
    choice.add_argument('--shorts',action='store_true',help='score the four short films, including a new render of the original sound effects used for the trailer')
    choice.add_argument('--headphones',action='store_true',help='rebuild the headphone mix from original instruments, sounds and HRIRs')
    args=parser.parse_args()
    (R/'cache').mkdir(exist_ok=True)
    (R/'log/export').mkdir(exist_ok=True,parents=True)
    stage=Path(tempfile.mkdtemp(dir=R/'cache',prefix='recreate-'))
    print('Stage',stage,flush=True)
    t=time.time()
    (stage/'src').mkdir()
    for d in ('cache/score','cache/mix','cache/workshop','log'):(stage/d).mkdir(parents=True)
    shutil.copytree(R/'src/score',stage/'src/score',ignore=shutil.ignore_patterns('__pycache__'))
    shutil.copy2(R/'src/timeline.py',stage/'src/timeline.py')
    shutil.copy2(R/'production/orchestra.json',stage/'cache/score/orchestra.json')
    (stage/'assets').symlink_to(R/'assets',target_is_directory=True)
    def do(*cmd):
        print('RUN',' '.join(cmd),round(time.time()-t,1),flush=True)
        subprocess.run([sys.executable,'-u',*cmd],check=True,cwd=stage)
    if args.headphones:
        do('src/score/compose.py','ABCDEFGHIJKL')
        do('src/score/compose.py','ABCDEFGHIJKL','--fx')
        do('src/score/aural.py','ABCDEFGHIJKL','--mix')
        pairs=[(stage/'cache/binaural/binaural.wav','一灯归-耳机空间混音.wav',480)]
        logname='remix-ears.json'
    elif args.shorts:
        for name in ('workshop/teaser.py','workshop/river_score.py','workshop/trailer_mix.py',
                     'poster/refrain.py','poster/return_song.py','finish/plan.json'):
            dest=stage/'src'/name
            dest.parent.mkdir(exist_ok=True)
            shutil.copy2(R/'src'/name,dest)
        do('src/score/compose.py','ABCDEFGHIJKL','--fx')
        do('src/workshop/river_score.py')
        do('src/workshop/trailer_mix.py')
        do('src/poster/refrain.py')
        do('src/poster/return_song.py')
        pairs=[(stage/'cache/workshop'/(name+'.wav'),'一灯归-'+title+'.wav',seconds)
               for name,title,seconds in [('music','镜头分解配乐',60),('trailer','预告混音',60),
                    ('poster','动态海报混音',15),('sky','两界同天',20)]]
        logname='remix-shorts.json'
    else:
        do('src/score/compose.py','ABCDEFGHIJKL')
        do('src/score/compose.py','ABCDEFGHIJKL','--fx')
        do('src/score/surround.py','ABCDEFGHIJKL')
        do('src/score/mastermix.py')
        pairs=[(p,p.name,480) for p in sorted((stage/'film/原声').glob('*.wav'))]
        logname='remix.json'
    results=[]
    for fresh,title,seconds in pairs:
        master=R/'film/原声'/title
        record=diff(fresh,master,seconds)
        record.update(title=title,source=digest(master),regenerated=digest(fresh))
        results.append(record)
        print(record,flush=True)
    assert len(results)==(1 if args.headphones else 4)
    (R/'log/export'/logname).write_text(json.dumps(results,indent=2,ensure_ascii=False))
    print('FINISHED',round(time.time()-t,1),'seconds',flush=True)
    if all(r['changed']==0 and r['source']==r['regenerated'] for r in results):
        # Remove only this invocation's reproducible test mix. The film directory stays untouched.
        assert stage.name.startswith('recreate-') and stage.parent==R/'cache'
        shutil.rmtree(stage)
    else:raise SystemExit('Retained test mix for comparison: '+str(stage))
if __name__=='__main__':main()
