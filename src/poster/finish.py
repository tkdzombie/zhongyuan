"""Capture the uninterrupted key-art move on Metal. Vertical native 4K master and phone edition."""
from pathlib import Path
import sys,shutil
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'finish'))
from deliver import *
master=ROOT/'master'/'Yideng_Vertical_Flock.mov'
base=ROOT/'cache/portrait_final'
def render(samples):
    if master.is_file():
        st=ffprobe(master)['streams'][0]
        assert int(st['nb_frames'])==360 and float(st['duration'])==15
        return
    for name in ['bin','src/poster','src/render']:(base/name).mkdir(parents=True,exist_ok=True)
    for name in ['assets','cache']:
        dst=base/name
        if not dst.exists():dst.symlink_to(ROOT/name)
    for name in ['poster','render']:
        for f in (ROOT/'src'/name).iterdir():
            if f.suffix in ('.mm','.h','.metal') or f.name=='build.sh':
                shutil.copy2(f,base/'src'/name/f.name)
    execute([str(base/'src/poster/build.sh')],LOG/'portrait.final.build.log')
    x=[base/'bin/portrait','-w','2160','-h','3840','-n',str(samples),'-tex','2048','-sm','7168','-vol','96','-f','0','-count','360','-raw','16']
    tmp=master.with_stem(master.stem+'.partial')
    y=[F,'-hide_banner','-loglevel','warning','-xerror','-nostdin','-y','-filter_threads','6','-f','rawvideo','-pix_fmt','rgba64le','-s','2160x3840','-framerate','24','-i','pipe:0','-vf',f'scale=out_color_matrix=bt709:in_range=full:out_range=tv:flags=lanczos+accurate_rnd+full_chroma_int,format=p210le,setsar=1,{SDR}','-c:v','prores_videotoolbox','-profile:v','hq','-bsf:v','prores_metadata=color_primaries=bt709:color_trc=bt709:colorspace=bt709','-tag:v','apch','-color_range','tv','-colorspace','bt709','-color_primaries','bt709','-color_trc','bt709','-an',tmp]
    with open(LOG/'portrait.final.render.log','wb') as log:
        log.write((' '.join(map(str,x))+'\n').encode());log.flush()
        p=sp.Popen(x,cwd=base,stderr=log,stdout=sp.PIPE)
        q=sp.Popen(y,stdin=p.stdout,stderr=log,stdout=log)
        p.stdout.close()
        b=q.wait();a=p.wait()
    if a or b:raise RuntimeError('Open portrait.final.render.log')
    st=ffprobe(tmp)['streams'][0]
    assert (st['width'],st['height'],int(st['nb_frames']),st['pix_fmt'])==(2160,3840,360,'yuv422p10le')
    tmp.replace(master)
def build_vertical(lite=False):
    name='Yideng_Phone.mp4' if lite else 'Yideng_Vertical.mp4'
    final=VIDEOS/name;temp=final.with_stem(final.stem+'.partial')
    width,height=(1080,1920) if lite else (2160,3840)
    video=['-c:v','libx264','-preset','slow','-threads','13','-crf','14','-profile:v','high','-level:v','4.2','-bsf:v','h264_metadata='+VUI,'-x264-params','ref=4:bframes=5:aq-mode=3:aq-strength=.83:vbv-maxrate=45000:vbv-bufsize=45000'] if lite else ['-c:v','hevc_videotoolbox','-q:v','77','-prio_speed','0','-profile:v','main10','-spatial_aq','1','-tag:v','hvc1','-bsf:v','hevc_metadata='+VUI]
    pix='yuv420p' if lite else 'p010le'
    cmd=[F,'-y','-nostdin','-xerror','-hide_banner','-threads','6','-i',master,'-i',VIDEOS/'music/poster.wav','-map','0:v:0','-map','1:a:0','-filter_threads','6','-vf',f'scale={width}:{height}:in_range=tv:out_range=tv:in_color_matrix=bt709:out_color_matrix=bt709:flags=lanczos+accurate_rnd+full_chroma_int,format={pix},setsar=1,{SDR}']+video+['-g','72','-color_primaries','bt709','-color_range','tv','-color_trc','bt709','-colorspace','bt709','-movflags','faststart+write_colr','-video_track_timescale','24000','-c:a','aac','-b:a','320k','-cutoff','20000','-metadata','title=中元 · 一灯归｜七月半，回家吃饭','-metadata:s:a:0','language=zho',temp]
    execute(cmd,LOG/(final.stem+'.log'))
    info=ffprobe(temp);v,a=info['streams']
    assert (v['width'],v['height'],int(v['nb_frames']),v['avg_frame_rate'])==(width,height,360,'24/1')
    assert (v.get('color_primaries'),v.get('color_space'),v.get('color_transfer'),v.get('color_range'))==('bt709','bt709','bt709','tv')
    assert (v['codec_tag_string'],v['pix_fmt'])==(('avc1','yuv420p') if lite else ('hvc1','yuv420p10le'))
    assert a['sample_rate']=='48000' and a['channels']==2 and abs(float(a['duration'])-15.)<.001
    execute([F,'-nostdin','-hide_banner','-xerror','-nostats','-threads','10','-i',temp,'-map','0','-f','null','-'],LOG/(final.stem+'.decode.log'))
    temp.replace(final)
    info['format']['filename']=str(final.name)
    (LOG/(final.stem+'.probe.json')).write_text(json.dumps(info,indent=2,ensure_ascii=False))
    h=digest(final);(LOG/(final.stem+'.sha256')).write_text(f'{h}  {final.name}\n')
    print(stamp(),'READY',final.name,final.stat().st_size,h,flush=True)
if __name__=='__main__':
    render(int(sys.argv[1]) if len(sys.argv)>1 else 240)
    build_vertical(False);build_vertical(True)
