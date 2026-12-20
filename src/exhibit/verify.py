"""Check exports from the bundled viewer across camera paths, frame sizes and timestamps."""
import sys,subprocess as sp,re,shutil,json,hashlib
from pathlib import Path
import numpy as np,soundfile as sf
BASE=Path(__file__).resolve().parents[2]
F=shutil.which('ffmpeg') or str(BASE/'bin/ffmpeg')
staging=Path(sys.argv[1] if len(sys.argv)>1 else BASE/'test/stage')
def test(file):
    shot=file.name.split('_')[0]
    if '_shot' in file.name:
        start,length=9840,120
    else:
        start,length=dict(K03=9915,R01=342,P01=302,C01=1963)[shot],8
    audio={'P01':'动态海报混音','R01':'两界同天'}.get(shot,'电影混音-立体声')
    source=BASE/'film/原声'/('一灯归-'+audio+'.wav')
    op=[F,'-hide_banner','-nostdin','-xerror','-i',str(file)]
    d=sp.run(op+['-vn','-c:a','pcm_s32le','-f','s32le','-'],capture_output=True,check=True)
    log=d.stderr.decode()
    before=sf.read(source,start=start*2000,frames=length*2000,dtype='int32',always_2d=True)[0]
    after=np.frombuffer(d.stdout,'<i4').reshape(-1,2)
    assert np.array_equal(before,after),(file,after.shape,before.shape)
    size=dict(K03='1920x804',R01='1920x1080',P01='1080x1920',C01='3840x1608')[shot]
    pix='yuv422p10le' if shot=='C01' else 'yuv420p'
    assert all(p in log for p in [size,'24 fps',pix,'bt709','pcm_s24le']),log
    cmd=op+['-an','-filter_threads','3','-vf','scale=192:108:flags=area,format=gray','-fps_mode','passthrough','-f','rawvideo','-']
    data=np.frombuffer(sp.run(cmd,capture_output=True,check=True).stdout,'u1').reshape(-1,108,192)
    diff=abs(np.diff(data.astype('f'),axis=0)).mean(axis=(1,2))
    assert len(data)==length and diff.min()>.01 and data.mean()>6
    info=dict(start=start,frames=length,format=pix,dimensions=size,movie=file.name,distinct=bool(diff.min()>.01),matched_values=int(after.size),pcm=hashlib.sha256(d.stdout).hexdigest())
    print(info)
    return info
results=[test(f) for f in sorted(staging.glob('*.mov')) if f.stem.endswith(('_quick','_shot'))]
(staging/'reel.json').write_text(json.dumps(results,indent=2))
