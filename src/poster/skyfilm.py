"""Mastering the closed 32-beat take. Render frame 0 through 479. 480 is the next 0."""
from pathlib import Path
import sys,shutil
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'finish'))
from deliver import *
master=ROOT/'master/Yideng_Circle.mov'
home=ROOT/'cache/circle'
def photograph(samples=240):
    master.parent.mkdir(exist_ok=True)
    if master.is_file():
        st=ffprobe(master)['streams'][0]
        assert (st['width'],st['height'],int(st['nb_frames']),st['pix_fmt'])==(3840,2160,480,'yuv422p10le')
        return
    for name in ('bin','src/poster','src/render'):(home/name).mkdir(parents=True,exist_ok=True)
    for name in ('assets','cache'):
        dst=home/name
        if not dst.exists():dst.symlink_to(ROOT/name)
    for name in ('poster','render'):
        for f in (ROOT/'src'/name).iterdir():
            if f.suffix in ('.mm','.h','.metal') or f.name=='circuit.sh':
                shutil.copy2(f,home/'src'/name/f.name)
    execute(['zsh',home/'src/poster/circuit.sh'],LOG/'circle.build.log')
    x=[home/'bin/circle','-w','3840','-h','2160','-n',str(samples),'-tex','2048','-sm','7168','-vol','104','-f','0','-count','480','-raw','16']
    tmp=master.with_stem(master.stem+'.partial')
    y=[F,'-hide_banner','-loglevel','warning','-xerror','-nostdin','-y','-filter_threads','6','-f','rawvideo','-pix_fmt','rgba64le','-s','3840x2160','-framerate','24','-i','pipe:0','-vf',f'scale=out_color_matrix=bt709:in_range=full:out_range=tv:flags=lanczos+accurate_rnd+full_chroma_int,format=p210le,setsar=1,{SDR}','-c:v','prores_videotoolbox','-profile:v','hq','-bsf:v','prores_metadata=color_primaries=bt709:color_trc=bt709:colorspace=bt709','-tag:v','apch','-color_range','tv','-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709','-an',tmp]
    with open(LOG/'circle.render.log','wb') as log:
        log.write((' '.join(map(str,x))+'\n').encode());log.flush()
        p=sp.Popen(x,cwd=home,stderr=log,stdout=sp.PIPE)
        q=sp.Popen(y,stdin=p.stdout,stderr=log,stdout=log)
        p.stdout.close()
        b=q.wait();a=p.wait()
    if a or b:raise RuntimeError('Check circle.render.log')
    st=ffprobe(tmp)['streams'][0]
    assert (st['width'],st['height'],int(st['nb_frames']),st['pix_fmt'])==(3840,2160,480,'yuv422p10le')
    tmp.replace(master)
    print(stamp(),'Completed the ProRes take',flush=True)
def distribute(small=False):
    name='Yideng_CircleHD.mp4' if small else 'Yideng_Circle.mov'
    final=VIDEOS/name;temp=final.with_stem(final.stem+'.partial')
    size=(1920,1080) if small else (3840,2160)
    sound=VIDEOS/'music/sky.wav'
    a0=ffprobe(sound)['streams'][0]
    assert int(a0['duration_ts'])==960000 and a0['codec_name']=='pcm_s24le' and a0['sample_rate']=='48000'
    h264=['-c:v','libx264','-preset','slow','-threads','13','-crf','13','-profile:v','high','-level:v','4.2','-bsf:v','h264_metadata='+VUI,'-x264-params','ref=4:bframes=5:aq-mode=3:aq-strength=.81:vbv-maxrate=48000:vbv-bufsize=48000']
    h265=['-c:v','hevc_videotoolbox','-q:v','78','-prio_speed','0','-profile:v','main10','-spatial_aq','1','-tag:v','hvc1','-bsf:v','hevc_metadata='+VUI]
    pix='yuv420p' if small else 'p010le'
    audio=['-c:a','aac','-b:a','384k','-cutoff','20000'] if small else ['-c:a','pcm_s24le']
    cmd=[F,'-y','-nostdin','-xerror','-hide_banner','-threads','6','-i',master,'-i',sound,'-map','0:v:0','-map','1:a:0','-filter_threads','6','-vf',f'scale={size[0]}:{size[1]}:in_range=tv:out_range=tv:in_color_matrix=bt709:out_color_matrix=bt709:flags=lanczos+accurate_rnd+full_chroma_int,format={pix},setsar=1,{SDR}']
    cmd+=(h264 if small else h265)+['-g','60','-color_primaries','bt709','-color_range','tv','-colorspace','bt709','-color_trc','bt709','-movflags','faststart+write_colr','-video_track_timescale','24000']+audio
    cmd+=['-metadata','title=中元 · 一灯归｜两界同天','-metadata:s:a:0','language=zho',temp]
    execute(cmd,LOG/(final.stem+'.log'))
    info=ffprobe(temp);v,a=info['streams']
    assert (v['width'],v['height'],int(v['nb_frames']),v['avg_frame_rate'])==(*size,480,'24/1')
    assert (v.get('color_primaries'),v.get('color_space'),v.get('color_transfer'),v.get('color_range'))==('bt709','bt709','bt709','tv')
    assert (v['codec_tag_string'],v['pix_fmt'])==(('avc1','yuv420p') if small else ('hvc1','yuv420p10le'))
    assert a['sample_rate']=='48000' and a['channels']==2 and int(a['duration_ts'])==960000 and float(a['start_time'])==0
    execute([F,'-nostdin','-hide_banner','-xerror','-nostats','-threads','10','-i',temp,'-map','0','-f','null','-'],LOG/(final.stem+'.decode.log'))
    temp.replace(final)
    info['format']['filename']=str(final.name)
    (LOG/(final.stem+'.probe.json')).write_text(json.dumps(info,indent=2,ensure_ascii=False))
    h=digest(final);(LOG/(final.stem+'.sha256')).write_text(f'{h}  {final.name}\n')
    print(stamp(),'READY',final.name,final.stat().st_size,h,flush=True)
if __name__=='__main__':
    photograph(int(sys.argv[1]) if len(sys.argv)>1 else 240)
    distribute();distribute(True)
