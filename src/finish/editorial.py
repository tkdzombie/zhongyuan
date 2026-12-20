"""Reconstruct the conform cuts as portable, reference-only OpenTimelineIO documents."""
import csv,json,sys,os,math
from pathlib import Path
from urllib.parse import quote,unquote
R=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(R/'cache/otio'))
sys.path.insert(0,str(R/'src/workshop'))
import opentimelineio as otio
from teaser import edit,PLAN
D=R/'film'/'剪辑'
D.mkdir(parents=True,exist_ok=True)
MASTER='中元·一灯归-ProRes-HQ.mov'
TRAILER='中元·一灯归-一分钟预告-4K.mp4'
C=otio.schema.MarkerColor
RT=otio.opentime.RationalTime
TR=otio.opentime.TimeRange
def moment(x):return RT(x,24)
def span(first,count):return TR(moment(first),moment(count))
def asset(filename,length):
    url=quote('../'+filename,safe='/')
    return otio.schema.ExternalReference(target_url=url,available_range=span(0,length))
def tag(label,at,color,metadata):
    return otio.schema.Marker(name=label,marked_range=span(at,1),color=color,metadata={'yideng':metadata})
def make(trailer=False):
    if trailer:
        cues=[]
        label='一灯归-一分钟预告'
        soundtrack='原声/一灯归-预告混音.wav'
        rows=edit()
        end=1440
    else:
        with (R/'doc/声画同步表.csv').open(encoding='utf-8-sig') as f:
            cues=list(csv.reader(f))[1:]
        assert len(cues)==225
        label='一灯归-正片'
        soundtrack='原声/一灯归-电影混音-立体声.wav'
        rows=[dict(shot=s['shot'],src=s['start'],frame=s['start'],length=s['length'],title=s['name']) for s in PLAN['shots']]
        end=11520
    timeline=otio.schema.Timeline(name=label,global_start_time=moment(0),
        metadata={'yideng':{'width':3840,'height':1608,'fps':24,'title':'中元 · 一灯归','color':'Rec.709 SDR'}})
    video=otio.schema.Track(name='画面',kind=otio.schema.TrackKind.Video)
    audio=otio.schema.Track(name='立体声',kind=otio.schema.TrackKind.Audio)
    for i,row in enumerate(rows):
        n=row['length'];start=row['frame'];src=row['src'];ch=src//960
        keys={'title':row['title'],'id':row['shot'],'master_first_frame':src,'in_frame':start,'sequence_frame_count':n,'chapter':PLAN['chapters'][ch]}
        # The two edge shots preserve the approved graded fades from the 4K trailer.
        edge=trailer and i in (0,len(rows)-1)
        p=asset(TRAILER,1440) if edge else asset(MASTER,11520)
        cut=otio.schema.Clip(name=row['shot']+'  '+row['title'],media_reference=p,
            source_range=span(start if edge else src,n),metadata={'yideng':keys})
        video.append(cut)
        if trailer:
            video.markers.append(tag(row['shot']+' '+row['title'],start,C.YELLOW,{'beat':row['beat'],'bpm':96,'master':src}))
        elif start%960==0:
            video.markers.append(tag(PLAN['chapters'][ch],start,C.YELLOW,{'chapter':ch+1,'bpm':PLAN['bpm'][ch]}))
    audio.append(otio.schema.Clip(name=Path(soundtrack).stem,media_reference=asset(soundtrack,end),source_range=span(0,end)))
    for cue in cues:
        f,sample,tc,shot,chapter,title,role,name,bpm,beat,drift=cue
        info={'source_sample_at_48k':int(sample),'nearest_frame':int(f),'bpm':int(bpm),'beat':float(beat),'ms_from_nearest_frame':float(drift),'shot':shot}
        audio.markers.append(tag(role+'  '+name,int(f),C.CYAN if role=='配乐' else C.ORANGE,info))
    timeline.tracks.extend([video,audio])
    return timeline,rows,end

def check(path,rows,end,preflight):
    tl=otio.adapters.read_from_file(str(path))
    assert tl.duration()==moment(end)
    v,a=tl.tracks
    assert len(v)==len(rows) and len(a)==1
    assert len(a.markers)==(225 if end==11520 else 0)
    assert len(v.markers)==(12 if end==11520 else 43)
    playhead=0
    for j,(cut,row) in enumerate(zip(v,rows)):
        target=unquote(cut.media_reference.target_url)
        assert cut.range_in_parent().start_time==moment(row['frame'])==moment(playhead)
        assert cut.duration()==moment(row['length'])
        assert cut.source_range.start_time==moment(row['frame'] if target.endswith(TRAILER) else row['src'])
        assert cut.source_range.end_time_exclusive()<=cut.media_reference.available_range.end_time_exclusive()
        playhead+=row['length']
    assert playhead==end
    for track in (v,a):
        for clip in track:
            ref=clip.media_reference
            target=(path.parent/unquote(ref.target_url)).resolve()
            assert target.is_relative_to(D.parent)
            if not preflight:assert target.is_file(),target
    print(path.name,len(v),'cuts',end,'frames',len(v.markers)+len(a.markers),'markers',flush=True)
if __name__=='__main__':
    test='--preflight' in sys.argv
    for trailer in (False,True):
        tl,rows,end=make(trailer)
        p=D/(tl.name+'.otio')
        tmp=p.with_stem(p.stem+'.work')
        otio.adapters.write_to_file(tl,str(tmp))
        check(tmp,rows,end,test)
        if test:tmp.unlink()
        else:tmp.replace(p)
