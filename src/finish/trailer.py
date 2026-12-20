"""Conform theatrical trailer from ProRes source packets, preserving every source frame exactly."""
from deliver import *
import sys,struct
sys.path.insert(0,str(ROOT/'src/workshop'))
from teaser import edit
STARTCODE=WORK/'teaser'
STARTCODE.mkdir(exist_ok=True,parents=True)
def packets(path):
    rows=sp.check_output(['ffprobe','-v','error','-select_streams','v:0','-show_packets','-show_entries','packet=pts_time,pos,size','-of','json',str(path)])
    packets=json.loads(rows)['packets']
    return [(int(p['pos']),int(p['size']),float(p['pts_time'])) for p in packets]
def verify(a,b):
    # Compare first and last kilobytes of every encoded ProRes sample as well as its byte count and PTS.
    def sig(fp,offset,size):
        fp.seek(offset)
        head=fp.read(1024)
        fp.seek(offset+size-1024)
        return head+fp.read(1024)
    path,start,n=a;packets_,temp=b
    table=packets(temp)
    assert len(table)==n,(path,n,len(table))
    with path.open('rb') as read,temp.open('rb') as dst:
        for i,(off,size,pts) in enumerate(table):
            src,sz,t=packets_[start+i]
            assert sz==size and abs(pts-i/24.)<1e-5 and abs(t-(start+i)/24.)<1e-5
            assert sig(read,src,sz)==sig(dst,off,size),(path,start,n,i)
def conform(rows):
    entries=['ffconcat version 1.0']; tabs={}
    for i,z in enumerate(rows):
        p=ROOT/'master'/(z['reel']+'.mov');start=z['src']%960;n=z['length']
        if p not in tabs:tabs[p]=packets(p)
        assert len(tabs[p])==960
        block=STARTCODE/f"t{i:02d}_{z['shot']}_{start}_{n}.mov"
        cmd=[F,'-nostdin','-v','warning','-xerror','-y','-ss',f'{start/24:.8f}','-i',p,'-map','0:v:0','-frames:v',str(n),'-c:v','copy','-an',block]
        if not block.exists() or block.stat().st_mtime<p.stat().st_mtime:
            execute(cmd,LOG/(block.stem+'.log'))
        verify((p,start,n),(tabs[p],block))
        entries.append("file '"+str(block)+"'")
        print('ok',z['shot'],start,n,flush=True)
    seq=STARTCODE/'cut.ffconcat';seq.write_text('\n'.join(entries)+'\n')
    return seq
def export(rows,preflight=False,share=False):
    f=conform(rows)
    n=sum(r['length'] for r in rows)
    if not preflight:assert n==1440
    duration=n/24.
    out=(STARTCODE/'test_teaser.mp4' if preflight else VIDEOS/'Yideng_60s.mp4')
    if share:
        out=STARTCODE/'test_short.mp4' if preflight else VIDEOS/'Yideng_Share.mp4'
    if out.exists() and not preflight:raise FileExistsError(out)
    tmp=out.with_stem(out.stem+'.partial')
    force=','.join(f"{r['frame']/24:.8f}" for r in rows)
    tr='in_range=tv:out_range=tv:in_color_matrix=bt709:out_color_matrix=bt709:flags=lanczos+accurate_rnd+full_chroma_int'
    cmd=[F,'-hide_banner','-nostdin','-y','-threads','6','-f','concat','-safe','0','-i',f,'-t',f'{duration:.9f}','-i',VIDEOS/'music/trailer.wav','-map','0:v:0','-map','1:a:0','-filter_threads','6','-vf',f'{SDR},fade=in:s=0:n=9,fade=out:s={n-23}:n=22,scale={tr},format=p010le,setsar=1,{SDR}','-c:v','hevc_videotoolbox','-profile:v','main10','-prio_speed','0','-q:v','76','-spatial_aq','1','-tag:v','hvc1','-bsf:v','hevc_metadata='+VUI,'-g','96','-force_key_frames',force,
          '-colorspace','bt709','-color_primaries','bt709','-color_range','tv','-color_trc','bt709','-c:a','aac','-profile:a','aac_low','-b:a','384k','-cutoff','20000','-movflags','+faststart+write_colr','-video_track_timescale','24000','-metadata','title=中元 · 一灯归｜一分钟预告','-metadata:s:a:0','language=zho',tmp]
    if share:
        video=['-vf',f'{SDR},fade=in:s=0:n=9,fade=out:s={n-23}:n=22,scale=1920:804:{tr},format=yuv420p,setsar=1,{SDR}',
               '-c:v','libx264','-threads:v','12','-profile:v','high','-level:v','4.1','-preset:v','slow','-b:v','11300k',
               '-tag:v','avc1','-bsf:v','h264_metadata='+VUI,'-g','96','-force_key_frames',force,
               '-x264-params','ref=4:aq-mode=3:aq-strength=0.82:deblock=-1,-1:bframes=5:min-keyint=1:vbv-bufsize=28500:vbv-maxrate=24400',
               '-passlogfile',STARTCODE/'share_pass']
        pass1=cmd[:cmd.index('-t')]+['-map','0:v:0','-filter_threads','5']+video+['-pass','1','-an','-f','null','-']
        execute(pass1,LOG/(out.stem+'.pass1.log'))
        cmd[cmd.index('-vf'):cmd.index('-colorspace')]=video+['-pass','2']
        cmd[cmd.index('-b:a')+1]='320k'
    if preflight:cmd[1:1]=['-loglevel','verbose']
    execute(cmd,LOG/(out.stem+'.log'))
    info=ffprobe(tmp)
    v,a=info['streams']
    expected=(1920,804,'yuv420p','avc1') if share else (3840,1608,'yuv420p10le','hvc1')
    assert (int(v['nb_frames']),v['avg_frame_rate'],v['width'],v['height'],v['pix_fmt'],v['codec_tag_string'])==(n,'24/1',*expected)
    if share:assert tmp.stat().st_size<97_000_000
    assert (v.get('color_primaries'),v.get('color_space'),v.get('color_transfer'),v.get('color_range'))==('bt709','bt709','bt709','tv')
    assert abs(float(a['duration'])-duration)<.001 and float(a['start_time'])==0 and a['sample_rate']=='48000' and a['channels']==2
    checklog=LOG/(out.stem+'.decode.log')
    execute([F,'-nostdin','-hide_banner','-xerror','-nostats','-threads','12','-i',tmp,'-map','0','-f','null','-'],checklog)
    assert int(re.findall(r'frame=\s*([0-9]+)',checklog.read_text())[-1])==n
    tmp.replace(out);info['format']['filename']=str(out.name)
    (LOG/(out.stem+'.probe.json')).write_text(json.dumps(info,indent=2,ensure_ascii=False))
    h=digest(out);(LOG/(out.stem+'.sha256')).write_text(f'{h}  {out.name}\n')
    print('READY',out.name,len(rows),'shots',n,'frames',duration,'s',out.stat().st_size,h,flush=True)
if __name__=='__main__':
    preflight='--preflight' in sys.argv
    ls=edit()
    if preflight:ls=[z for z in ls if z['beat']<80]
    export(ls,preflight,'--share' in sys.argv)
