"""Create a frame-locked tour of the models with a moving split screen. Each section encodes separately."""
from review import *
import argparse
from contextlib import ExitStack
from time import perf_counter
FF=str(ROOT/'bin/ffmpeg')
def target(j):
    return workdir()/f'card_{j+1:02d}.mp4'
def read(p,pos=0):
    v='format=rgb24'
    if p.suffix=='.mp4' or p.name.endswith('ProRes-HQ.mov'):v=f'scale={W}:{H}:in_color_matrix=bt709:in_range=tv:out_range=full:flags=lanczos+accurate_rnd+full_chroma_int,'+v
    return sp.Popen([FF,'-nostdin','-loglevel','error','-xerror','-filter_threads','2','-threads','2','-ss',f'{pos/24:.10f}','-i',str(p),'-map','0:v:0','-vf',v,'-frames:v','120','-f','rawvideo','-pix_fmt','rgb24','-threads','2','pipe:1'],stdout=sp.PIPE)
def write(out):
    return sp.Popen([FF,'-nostdin','-loglevel','warning','-nostats','-xerror','-filter_threads','2','-y','-framerate','24','-s','1920x1080','-f','rawvideo','-pix_fmt','rgb24','-i','pipe:0','-an','-vf','scale=out_color_matrix=bt709:in_range=full:out_range=tv:flags=lanczos+accurate_rnd,format=yuv420p,setsar=1,setparams=range=tv:color_primaries=bt709:color_trc=bt709:colorspace=bt709','-c:v','libx264','-threads','6','-profile:v','high','-level:v','4.2','-preset','slow','-crf','13.5','-x264-params','ref=4:aq-mode=3:aq-strength=.78:deblock=-1,-1:bframes=4','-g','120','-colorspace','bt709','-color_range','tv','-color_primaries','bt709','-color_trc','bt709','-video_track_timescale','24000',str(out)],stdin=sp.PIPE)
def grab(src):
    data=src.stdout.read(W*H*3)
    assert len(data)==W*H*3,len(data)
    return np.frombuffer(data,dtype=np.uint8).reshape(H,W,3)
def cut(j):
    now=perf_counter()
    start=CARDS[j][0]
    v=ROOT/'film/中元·一灯归-ProRes-HQ.mov'
    source_start=start
    if not v.exists():
        v=final(j);source_start=start%960
        assert v.stem==REELS[start//960],v
    t=target(j)
    tmp=t.with_stem(t.stem+'.partial')
    print('Begin',j+1,'frame',start,'using',v.name,flush=True)
    with ExitStack() as stack:
        feeds=[stack.enter_context(read(p,k)) for p,k in [(clip(j,3),0),(clip(j,4),0),(v,source_start)]]
        dst=stack.enter_context(write(tmp))
        for n in range(120):
            frame=render(j,n,*[grab(p) for p in feeds])
            assert frame.nbytes==W*1080*3
            dst.stdin.write(memoryview(frame))
        dst.stdin.close()
        for p in feeds:
            assert not p.stdout.read()
            assert p.wait()==0
        assert dst.wait()==0
    tmp.replace(t)
    print('OK',j+1,round(perf_counter()-now,2),'s,',round(t.stat().st_size/1e6,2),'MB',flush=True)
def publish():
    m=workdir()/'music.wav'
    seq=workdir()/'cards.ffconcat'
    dest=ROOT/'film/中元·一灯归-三维镜头分解.mp4'
    tmp=dest.with_stem(dest.stem+'.partial')
    entries=['ffconcat version 1.0']
    for j in range(12):
        assert target(j).exists()
        entries += ["file '"+str(target(j))+"'",'duration 5']
    seq.write_text('\n'.join(entries)+'\n')
    sp.run([FF,'-loglevel','error','-xerror','-y','-f','concat','-safe','0','-i',str(seq),'-i',str(m),'-map','0:v','-map','1:a:0','-c:v','copy','-bsf:v','h264_metadata=colour_primaries=1:transfer_characteristics=1:matrix_coefficients=1:video_full_range_flag=0','-colorspace','bt709','-color_range','tv','-color_primaries','bt709','-color_trc','bt709','-c:a','aac','-b:a','320k','-cutoff','20000','-video_track_timescale','24000','-movflags','faststart+write_colr','-metadata','title=中元 · 一灯归｜三维镜头分解','-metadata:s:a:0','language=zho',str(tmp)],check=True)
    sp.run([FF,'-hide_banner','-nostats','-xerror','-i',str(tmp),'-map','0:v:0','-map','0:a','-f','null','-'],check=True)
    v=cv2.VideoCapture(str(tmp))
    assert int(v.get(cv2.CAP_PROP_FRAME_COUNT))==1440
    assert abs(v.get(cv2.CAP_PROP_FPS)-24.)<.0001
    v.release()
    meta=sp.run([FF,'-nostdin','-hide_banner','-i',tmp],stdout=sp.PIPE,stderr=sp.STDOUT).stdout.decode()
    assert 'yuv420p(tv, bt709, progressive)' in meta,meta
    tmp.replace(dest)
    print('ready',dest,dest.stat().st_size,flush=True)
if __name__=='__main__':
    ap=argparse.ArgumentParser()
    ap.add_argument('shots',nargs='*',type=int)
    ap.add_argument('--publish',action='store_true')
    opt=ap.parse_args()
    for i in opt.shots:cut(i-1)
    if opt.publish:publish()
