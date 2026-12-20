"""Make and verify the film's Scope screening copy. Requires DCP-o-matic, FFmpeg and ffprobe."""
from pathlib import Path
import sys,hashlib,json,xml.etree.ElementTree as ET
import os,subprocess as sp,time,shutil,argparse
ROOT=Path(__file__).resolve().parents[2]
os.chdir(ROOT)
WORK=ROOT/'cache/cinema'
LOG=ROOT/'log/dcp'
FF=shutil.which('ffmpeg') or str(ROOT/'bin/ffmpeg')
PROBE=shutil.which('ffprobe') or 'ffprobe'
def probe(file):
    return json.loads(sp.check_output([PROBE,'-v','error','-show_format','-show_streams','-of','json',file]))['streams']
def fingerprint(content,track):
    cmd=['-map',track,'-c','copy'] if track.startswith('0:v:') else ['-map',track,'-c:a','pcm_s24le']
    return sp.check_output([FF,'-hide_banner','-nostdin','-xerror','-v','error','-i',content]+cmd+['-f','hash','-hash','SHA256','-'],text=True).strip().split('=')[-1]
def digest(path):
    job=hashlib.sha256()
    with path.open('rb') as f:
        while chunk:=f.read(8<<20):job.update(chunk)
    return job.hexdigest()
def execute(args,out):
    print(time.strftime('%H:%M:%S'),Path(args[0]).name,out.name,flush=True)
    with out.open('wb') as f:
        p=sp.run(list(map(str,args)),stdin=sp.DEVNULL,stdout=f,stderr=sp.STDOUT)
    if p.returncode:
        print(out.read_text(errors='replace')[-1200:])
        raise RuntimeError(out)
def prepare(film):
    assert film.exists(),film
    src=probe(film)
    audio=[s for s in src if s['codec_type']=='audio']
    video=[s for s in src if s['codec_type']=='video'][0]
    track=next(i for i,s in enumerate(audio) if s['channels']==6)
    assert video['codec_name']=='prores' and int(video['nb_frames'])==11520
    assert video['color_range']=='tv' and video['color_space']=='bt709'
    assert (audio[track]['codec_name'],audio[track]['sample_rate'])==('pcm_s24le','48000')
    source=WORK/'Scope51.mov'
    if not source.exists():
        tmp=WORK/'Scope51.partial.mov'
        execute([FF,'-nostdin','-hide_banner','-y','-xerror','-i',film,'-map','0:v:0','-map',f'0:a:{track}',
            '-map_chapters','-1','-map_metadata','-1','-c','copy','-metadata:s:a:0','language=zxx','-video_track_timescale','24000',tmp],LOG/'source.txt')
        v,a=probe(tmp)
        assert v['codec_tag_string']=='apch' and v['avg_frame_rate']=='24/1' and int(v['nb_frames'])==11520
        assert a['channels']==6 and a['codec_name']=='pcm_s24le' and int(a['nb_frames'])==23040000
        tmp.replace(source)
    print('Verifying projection source',flush=True)
    if not (LOG/'origin.json').exists():
        known={k:fingerprint(film,k) for k in ('0:v:0',f'0:a:{track}')}
        assert fingerprint(source,'0:v:0')==known['0:v:0']
        assert fingerprint(source,'0:a:0')==known[f'0:a:{track}']
        (LOG/'origin.json').write_text(json.dumps(known,indent=2))
    return source
def encode(src,tools,threads):
    out=WORK/'Scope'
    cfg=WORK/'conf'
    cfg.mkdir(exist_ok=True,parents=True)
    meta=out/'metadata.xml'
    if not meta.exists():
        cmd=[tools/'dcpomatic2_create','--config',cfg,'-o',out,'-n','YiDengGui','-c','SHR','--fourk','--twod','--container-ratio','239','--no-encrypt','--standard','SMPTE','-a','6','-f','24','--video-bit-rate','226','--colourspace','srgb',src]
        execute(cmd,LOG/'create.txt')
    doc=ET.parse(meta)
    r=doc.getroot()
    assert r.findtext('Resolution')=='4K' and r.findtext('Container')=='239'
    assert r.findtext('AudioChannels')=='6' and r.findtext('VideoFrameRate')=='24'
    item=r.find('Playlist/Content')
    assert item.findtext('VideoLength')=='11520' and item.findtext('Range')=='video'
    assert Path(item.findtext('Path')).samefile(src)
    assert item.findtext('AudioGain')=='0' and item.findtext('AudioDelay')=='0'
    coeffs=[(int(node.get('input')),int(node.get('output')),float(node.text)) for node in item.findall('.//Gain') if float(node.text)]
    assert sorted(coeffs)==[(i,i,1.)for i in range(6)]
    mat=item.find('ColourConversion')
    assert mat.findtext('InputTransferFunction/Type')=='ModifiedGamma'
    assert mat.findtext('InputTransferFunction/Power')=='2.4'
    assert mat.findtext('OutputGamma')=='2.6'
    # The Metal tone curve is sRGB. Only its Y'CbCr packing uses the 709 matrix.
    mat.find('YUVToRGB').text='1'
    for key,value in [('NameLanguage','zh-Latn'),('AudioLanguage','zxx'),('ReleaseTerritory','CN')]:
        el=r.find(key)
        if el is None:el=ET.SubElement(r,key)
        el.text=value
    doc.write(meta,encoding='UTF-8',xml_declaration=True)
    cli=[tools/'dcpomatic2_cli','--config',cfg,'--no-remote']
    execute(cli+['dump',out],LOG/'summary.txt')
    desc=(LOG/'summary.txt').read_text()
    print(desc[:165],flush=True)
    assert all(a in desc for a in ('DCI Scope at 4K','Duration 00:08:00:00','SMPTE unencrypted','custom colour conversion','0 gain'))
    begin=time.monotonic()
    executable=['/usr/bin/nice','-n','9']+cli+['--threads',str(threads),'make-dcp',out]
    execute(executable,LOG/'encode.txt')
    print('Encoding ended in',round(time.monotonic()-begin,1),'s',flush=True)
    directories=[p for p in out.glob('YiDengGui_*')if p.is_dir()and(p/'ASSETMAP.xml').is_file()]
    assert len(directories)==1
    return directories[0]
def confirm(pack,tools,reference,frames,label):
    checks=LOG/(label+'-verification.txt')
    execute([tools/'dcpomatic2_verify_cli','-q','-o',checks,pack],LOG/(label+'-verify-log.txt'))
    lines=checks.read_text()
    assert not any(x in lines.lower() for x in ['error:','warning:','failed','invalid ']),lines
    assert 'under the limit' in lines and 'unencrypted' in lines
    src=next(pack.glob('j2c*.mxf'))
    sound=next(pack.glob('pcm*.mxf'))
    video=probe(src)[0];audio=probe(sound)[0]
    assert video['codec_name']=='jpeg2000' and (video['width'],video['height'],video['pix_fmt'])==(4096,1716,'xyz12le')
    assert audio['channels']==6 and audio['codec_name']=='pcm_s24le' and audio['sample_rate']=='48000'
    assert abs(float(audio['duration'])-frames/24)<.0001
    assert abs(float(video['duration'])-frames/24)<.0001
    proc=sp.check_output([PROBE,'-v','error','-show_entries','packet=pts,duration,size','-of','json',src])
    stamps=json.loads(proc)['packets']
    assert len(stamps)==frames
    assert video['time_base']=='1/24' and all(int(x['pts'])==i and int(x['duration'])==1 for i,x in enumerate(stamps))
    sizes=[int(k['size'])for k in stamps]
    assert max(sizes)*8*24<=250000000
    ref=fingerprint(reference,'0:a:0')
    assert fingerprint(sound,'0:a:0')==ref
    ledger=dict(title=pack.name,frames=frames,size=[4096,1716],format='SMPTE 4K Scope XYZ 12 bit',fps=24,
      audio='5.1 PCM 24 bit 48 kHz',reference_audio_sha256=ref,audio_samples=frames*2000,
      payload_mean_mbps=round(sum(sizes)*.000008*24/frames,4),payload_max_mbps=round(max(sizes)*.000008*24,4),
      files=[])
    for p in sorted(pack.iterdir()):
        if p.name.startswith('.'):continue
        assert p.is_file() and not p.is_symlink()
        ledger['files'].append(dict(name=p.name,bytes=p.stat().st_size,sha256=digest(p)))
    assert len(ledger['files'])==6
    (LOG/(label+'-report.json')).write_text(json.dumps(ledger,indent=2))
    (LOG/(label+'-files.sha256')).write_text(''.join(x['sha256']+'  '+x['name']+'\n' for x in ledger['files']))
    print(label,frames,'frames. Mean/max Mbit/s',ledger['payload_mean_mbps'],ledger['payload_max_mbps'],'audio hash',ref,flush=True)
    return ledger
def main():
    parser=argparse.ArgumentParser()
    parser.add_argument('--tools',type=Path,default=WORK/'bin/DCP-o-matic 2.app/Contents/MacOS')
    parser.add_argument('--source',type=Path,default=ROOT/'film/中元·一灯归-ProRes-HQ.mov')
    parser.add_argument('--threads',type=int,default=12)
    parser.add_argument('--trial',action='store_true')
    parser.add_argument('--verify',action='store_true')
    args=parser.parse_args()
    WORK.mkdir(exist_ok=True,parents=True);LOG.mkdir(exist_ok=True,parents=True)
    if args.trial:
        confirm(next(p for p in (WORK/'trial').glob('YiDengGui_*') if p.is_dir()),args.tools,WORK/'sample.mov',192,'trial')
        return
    if args.verify:
        pack=next((ROOT/'delivery/DCP').glob('YiDengGui_*'))
        confirm(pack,args.tools,ROOT/'film/原声/一灯归-电影混音-5.1.wav',11520,'scope')
        return
    src=prepare(args.source.resolve())
    pack=encode(src,args.tools,args.threads)
    ledger=confirm(pack,args.tools,src,11520,'scope')
    folder=ROOT/'delivery/DCP'
    folder.mkdir(parents=True,exist_ok=True)
    final=folder/pack.name
    if not final.exists():sp.run(['/bin/cp','-cR',pack,final],check=True)
    for entry in ledger['files']:
        assert digest(final/entry['name'])==entry['sha256']
    print('STAGED',final,flush=True)
if __name__=='__main__':main()
