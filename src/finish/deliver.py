"""Bitstream assembly, theatrical mix and web/playback versions. Requires ffmpeg and ffprobe.
Run in the Studio copy of the project. The --test mode uses the benchmark reel only.
"""
from pathlib import Path
import argparse,subprocess as sp,json,os,time,hashlib,re
import labels
HERE=Path(__file__).resolve().parent
ROOT=HERE.parent.parent
os.chdir(ROOT)
PLAN=json.loads((HERE/'plan.json').read_text())
WORK=ROOT/'cache'/'export'
VIDEOS=ROOT/'delivery'
LOG=ROOT/'log'/'export'
for p in [WORK,VIDEOS,LOG]:p.mkdir(exist_ok=True,parents=True)
F='ffmpeg'
# Set both frame attachments and the VUI in the encoded elementary stream.
SDR='setparams=range=tv:color_primaries=bt709:color_trc=bt709:colorspace=bt709'
VUI='colour_primaries=1:transfer_characteristics=1:matrix_coefficients=1:video_full_range_flag=0'
def ffprobe(p,count=False):
    cmd=['ffprobe','-v','error','-show_streams','-show_format','-show_chapters','-of','json']
    if count:cmd+=['-count_packets']
    return json.loads(sp.check_output(cmd+[str(p)]))
def execute(cmd,log):
    with open(log,'wb') as f:
        f.write((' '.join(map(str,cmd))+'\n').encode())
        f.flush()
        r=sp.run(list(map(str,cmd)),stdout=f,stderr=sp.STDOUT)
    if r.returncode!=0:
        print(Path(log).read_text(errors='replace')[-2600:],flush=True)
        raise RuntimeError(log)
def digest(p):
    h=hashlib.sha256()
    with open(p,'rb') as f:
        while a:=f.read(8<<20):h.update(a)
    return h.hexdigest()
def stamp():return time.strftime('%Y-%m-%d %H:%M:%S UTC',time.gmtime())
def chapterfile(test):
    duration=16 if test else 480
    names=PLAN['chapters'][:2] if test else PLAN['chapters']
    meta=[';FFMETADATA1']+[f'{k}={v}' for k,v in PLAN['meta'].items()]
    for i,name in enumerate(names):
        meta+=['[CHAPTER]','TIMEBASE=1/24',f'START={24*duration*i//len(names)}',f'END={24*duration*(i+1)//len(names)}',f'title={i+1:02d}  {name}']
    f=WORK/('test.ffmeta' if test else 'film.ffmeta')
    f.write_text('\n'.join(meta)+'\n')
    return f
def footage(test):
    if test:return ['-f','concat','-safe','0','-i',ROOT/'cache/bench/joined.txt']
    f=WORK/'film.ffconcat'
    entries=['ffconcat version 1.0']
    for reel in PLAN['reels']:
        m=ROOT/'master'/(reel+'.mov')
        info=ffprobe(m)
        s=info['streams'][0]
        assert (s['codec_name'],s['codec_tag_string'],s['pix_fmt'])==('prores','apch','yuv422p10le')
        assert (s['width'],s['height'],s['r_frame_rate'],s['nb_frames'])==(3840,1608,'24/1','960')
        assert s['time_base']=='1/12288' and float(s['duration'])==40.0 and float(s['start_time'])==0.0
        entries+=["file '"+str(m)+"'",'duration 40.000000']
    f.write_text('\n'.join(entries)+'\n')
    return ['-f','concat','-safe','0','-i',f]
def check(p,edition,test,channels,full=True):
    s=ffprobe(p)
    dur=16 if test else 480
    v=[st for st in s['streams'] if st['codec_type']=='video']
    a=[st for st in s['streams'] if st['codec_type']=='audio']
    assert len(v)==1 and len(a)==len(channels)
    v=v[0]
    w,h,pix,tag={'HQ':(3840,1608,'yuv422p10le','apch'),'4K':(3840,1608,'yuv420p10le','hvc1'),'HD':(1920,804,'yuv420p','avc1'),'Ears':(3840,1608,'yuv420p10le','hvc1')}[edition]
    print('Picture',v['codec_name'],v['profile'],v['pix_fmt'],v['codec_tag_string'],v['nb_frames'],v.get('bit_rate'),v.get('color_range'),v.get('color_space'),v.get('color_primaries'),v.get('color_transfer'),flush=True)
    print('Chapter count',len(s['chapters']),'duration',s['format']['duration'],flush=True)
    for i,x in enumerate(a):
        print('Audio',x['codec_name'],x['sample_rate'],x['channels'],x.get('channel_layout'),x.get('duration'),x['disposition']['default'],flush=True)
    assert (v['width'],v['height'],v['pix_fmt'],v['codec_tag_string'])==(w,h,pix,tag)
    assert v['r_frame_rate']=='24/1' and v['avg_frame_rate']=='24/1' and int(v['nb_frames'])==dur*24 and float(v['start_time'])==0.
    assert (v.get('color_space'),v.get('color_transfer'),v.get('color_primaries'))==('bt709',)*3
    assert v.get('color_range')=='tv'
    assert float(v['duration'])==dur and abs(float(s['format']['duration'])-dur)<.001
    assert len(s['chapters'])==(2 if test else 12)
    for i,c in enumerate(s['chapters']):
        assert abs(float(c['start_time'])-dur*i/len(s['chapters']))<.0001 and c['tags']['title'].endswith(PLAN['chapters'][i])
    for st,n in zip(a,channels):
        assert st['sample_rate']=='48000' and st['channels']==n
        assert st['codec_name']==('pcm_s24le' if edition in ('HQ','Ears') else 'aac')
        assert abs(float(st['duration'])-dur)<.001 and float(st['start_time'])==0.
        assert st['disposition']['default']==int(n==2)
    assert p.stat().st_size>1000000
    if full:
        # Decode every video and audio packet. Check both spatial and stereo tracks.
        lg=LOG/(p.stem+'.decode.log')
        execute([F,'-hide_banner','-nostdin','-nostats','-xerror','-threads','12','-i',p,'-map','0:v:0','-map','0:a','-f','null','-'],lg)
        assert int(re.findall(r'frame=\s*([0-9]+)',lg.read_text())[-1])==dur*24
    return s
def build(edition,test=False,q=76,crf=15.,out=None,review=True):
    name=('check_' if test else 'Yideng_')+edition+('.mov' if edition=='HQ' else '.mp4')
    if out:name=out
    dest=(WORK if test else VIDEOS)/name
    temp=dest.with_stem(dest.stem+'.partial')
    if dest.exists() and not test:raise FileExistsError(dest)
    channels=[2] if edition=='HD' else [2,6]
    print(stamp(),edition,'begin',flush=True)
    # Keep sample timestamps from the WAV and the source reels. Do not use shortest on audio tails.
    cmd=[F,'-y','-hide_banner','-nostdin','-benchmark','-threads','6']+footage(test)
    for channel in channels:
        t=VIDEOS/'music'/('stereo.wav' if channel==2 else 'surround.wav')
        assert t.is_file()
        if test:cmd+=['-ss','388','-t','16']
        cmd+=['-i',t]
    meta=str(len(channels)+1)
    cmd+=['-f','ffmetadata','-i',chapterfile(test),'-map','0:v:0','-map','1:a:0']
    if len(channels)>1:cmd+=['-map','2:a:0']
    cmd+=['-map_metadata',meta,'-map_chapters',meta,'-metadata:s:v:0','handler_name=中元 · 一灯归','-metadata:s:a:0','handler_name=原声 · 立体声','-metadata:s:a:0','language=zho','-disposition:a:0','default']
    if len(channels)>1:
        cmd+=['-metadata:s:a:1','handler_name=原声 · 5.1 环绕声','-metadata:s:a:1','language=zho','-disposition:a:1','0']
    for i,nc in enumerate(channels):
        cmd+=['-metadata:s:a:'+str(i),'title='+labels.reserve(nc)]
        if edition=='HQ':cmd+=['-metadata:s:a:'+str(i),'language=chi']
    if edition=='HQ':
        cmd+=['-c:v','copy','-bsf:v','prores_metadata=color_primaries=bt709:color_trc=bt709:colorspace=bt709','-tag:v','apch','-c:a','pcm_s24le']
    else:
        keyframes=','.join(f"{s['start']/24:.8f}" for s in PLAN['shots']) if not test else 'expr:gte(t,n_forced*2)'
        tr='in_range=tv:out_range=tv:in_color_matrix=bt709:out_color_matrix=bt709:flags=lanczos+accurate_rnd+full_chroma_int'
        cmd+=['-filter_threads','6','-force_key_frames',keyframes]
        if edition=='4K':
            cmd+=['-vf',f'scale={tr},format=p010le,setsar=1,{SDR}','-c:v','hevc_videotoolbox','-profile:v','main10','-q:v',str(q),'-prio_speed','0','-spatial_aq','1','-g','96','-tag:v','hvc1','-bsf:v','hevc_metadata='+VUI]
        else:
            cmd+=['-vf',f'scale=1920:804:{tr},format=yuv420p,setsar=1,{SDR}','-c:v','libx264','-threads:v','16','-preset','slow','-crf',str(crf),'-profile:v','high','-level:v','4.1','-x264-params','aq-mode=3:aq-strength=0.86:keyint=96:min-keyint=1:bframes=5:ref=5:deblock=-1,-1:vbv-maxrate=48000:vbv-bufsize=48000','-tag:v','avc1','-bsf:v','h264_metadata='+VUI]
        cmd+=['-c:a','aac','-profile:a','aac_low','-b:a:0','384k' if edition=='4K' else '320k','-cutoff:a:0','20000']
        if len(channels)>1:cmd+=['-b:a:1','768k','-cutoff:a:1','20000']
    cmd+=['-color_range','tv','-color_primaries','bt709','-color_trc','bt709','-colorspace','bt709','-movflags','+faststart+write_colr','-video_track_timescale','24000',temp]
    execute(cmd,LOG/(dest.stem+'.log'))
    labels.assign(temp,channels)
    print(stamp(),edition,'encoded',flush=True)
    s=check(temp,edition,test,channels,review)
    temp.replace(dest)
    s['format']['filename']=str(dest.name)
    (LOG/(dest.stem+'.probe.json')).write_text(json.dumps(s,indent=2,ensure_ascii=False))
    hash_=digest(dest)
    (LOG/(dest.stem+'.sha256')).write_text(f'{hash_}  {dest.name}\n')
    print(stamp(),edition,'READY',dest.name,dest.stat().st_size,hash_,flush=True)
if __name__=='__main__':
    ap=argparse.ArgumentParser()
    ap.add_argument('editions',nargs='+',choices=['HQ','4K','HD'])
    ap.add_argument('--test',action='store_true')
    ap.add_argument('--q',type=int,default=76)
    ap.add_argument('--crf',type=float,default=15.)
    args=ap.parse_args()
    for e in args.editions:build(e,args.test,args.q,args.crf)
