"""Attach the headphone mix. Every video packet and presentation timestamp must match the 4K release."""
from deliver import *
import sys
from fractions import Fraction
def packets(p):
    details=json.loads(sp.check_output(['ffprobe','-v','error','-select_streams','v:0','-show_packets','-show_streams',
         '-show_entries','stream=time_base,extradata_hash:packet=pts,dts,duration,size,data_hash','-show_data_hash','sha256','-of','json',p]))
    v=details['streams'][0]
    tb=Fraction(v['time_base'])
    all_=[(int(row['pts'])*tb,int(row['dts'])*tb,int(row['duration'])*tb,int(row['size']),row['data_hash']) for row in details['packets']]
    assert sorted(v[0] for v in all_)==[Fraction(i,24) for i in range(11520)]
    assert set(v[2] for v in all_)=={Fraction(1,24)}
    return v['extradata_hash'],all_
def mux():
    movie=VIDEOS/'Yideng_4K.mp4'
    wav=VIDEOS/'music/ears.wav'
    src=ffprobe(wav)['streams'][0]
    assert src['codec_name']=='pcm_s24le' and src['sample_rate']=='48000' and src['channels']==2
    assert float(src['duration'])==480.
    dest=VIDEOS/'Yideng_Ears.mov'
    temp=dest.with_stem(dest.stem+'.partial')
    if not dest.is_file():
        cmd=[F,'-nostdin','-y','-hide_banner','-xerror','-i',movie,'-i',wav,'-map','0:v:0','-map','1:a:0',
             '-map_chapters','0','-map_metadata','0','-metadata','title=中元 · 一灯归  /  耳机空间混音',
             '-metadata:s:a:0','handler_name=耳机 · 双耳混音','-metadata:s:a:0','language=chi',
             '-metadata:s:a:0','title=Binaural Headphones','-disposition:a:0','default',
             '-c:v','copy','-tag:v','hvc1','-c:a','copy','-color_range','tv','-color_primaries','bt709',
             '-color_trc','bt709','-colorspace','bt709','-movflags','+faststart+write_colr','-video_track_timescale','24000',temp]
        execute(cmd,LOG/'Yideng_Ears.log')
    else:temp=dest
    print('Verifying streams',temp,flush=True)
    data=check(temp,'Ears',False,[2],full=False)
    a=next(s for s in data['streams'] if s['codec_type']=='audio')
    assert a['codec_name']=='pcm_s24le' and int(a['nb_frames'])==23040000
    head,video=packets(movie)
    meta,frames=packets(temp)
    assert head==meta
    assert frames==video
    def sound(p):
        return sp.check_output([F,'-nostdin','-v','error','-xerror','-i',p,'-map','0:a:0','-c','copy','-f','hash','-hash','sha256','-'],text=True).strip()
    audio=sound(wav)
    assert sound(temp)==audio
    if temp!=dest:temp.replace(dest)
    data['format']['filename']=dest.name
    (LOG/'Yideng_Ears.probe.json').write_text(json.dumps(data,ensure_ascii=False,indent=2))
    (LOG/'Yideng_Ears.sha256').write_text(digest(dest)+'  '+dest.name+'\n')
    result=dict(frames=len(video),discrepancies=0,extra=head,reference='Yideng_4K.mp4',pcm=audio,source_wav=digest(wav))
    (LOG/'Yideng_Ears.quality.json').write_text(json.dumps(result,indent=2))
    print('VERIFIED',result,flush=True)
if __name__=='__main__':mux()
