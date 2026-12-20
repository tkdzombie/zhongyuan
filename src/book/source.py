"""Prepare press-size JPEG copies of the film's 16-bit gallery for embedding."""
from pathlib import Path
import concurrent.futures as cf
import os,subprocess as sp,shutil
R=Path(__file__).resolve().parents[2]
D=R/'film'
TMP=R/'tmp/pdfs'
ART=TMP/'stage'
ART.mkdir(exist_ok=True,parents=True)
FF=shutil.which('ffmpeg')or str(R/'bin/ffmpeg')
def convert(item):
    target,source,width=item
    dest=ART/(target+'.jpg')
    if not source.is_file():raise FileNotFoundError(source)
    if dest.exists()and dest.stat().st_mtime>source.stat().st_mtime:return
    sp.run([FF,'-nostdin','-v','error','-xerror','-y','-threads','2','-filter_threads','2','-i',source,'-vf',f'scale={width}:-2:out_range=full:out_color_matrix=bt601:flags=lanczos+accurate_rnd+full_chroma_int,format=yuvj444p','-q:v','2','-frames:v','1','-threads','2',dest],check=True)
    print(target,dest.stat().st_size,flush=True)
def prepare():
    jobs=[(str(i),next((D/'剧照').glob('%02d-*.png'%i)),3360 if i not in (7,11,12,15,19)else 4128)for i in range(1,25)]
    jobs+= [('cover',D/'中元·一灯归-横版海报-8K.png',3600),('portrait',D/'中元·一灯归-竖版海报-8K.png',1680),
            ('horizon',D/'剧照/两界同天-8K.png',3600)]
    for p in ('wire','clay','color','depth'):
        shot=ART/(p+'.png')
        if shot.exists():jobs.append((p,shot,2400))
    with cf.ThreadPoolExecutor(max_workers=2) as pool:list(pool.map(convert,jobs))
if __name__=='__main__':prepare()
