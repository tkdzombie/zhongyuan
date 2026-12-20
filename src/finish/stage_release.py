"""Assemble the Studio viewing folder from the verified delivery files on the same drive."""
import argparse,json,os,hashlib,subprocess as sp
from pathlib import Path
R=Path(__file__).resolve().parents[2]
os.chdir(R)
out=Path('film')
delivery=Path('delivery')
log=Path('log/export')
video={'4K':'4K.mp4','HD':'高清.mp4','HQ':'ProRes-HQ.mov','60s':'一分钟预告-4K.mp4','Share':'一分钟预告-分享版.mp4',
    'Vertical':'动态海报-4K.mp4','Phone':'动态海报-手机.mp4','BTS':'三维镜头分解.mp4',
    'Circle':'两界同天-4K.mov','CircleHD':'两界同天-高清.mp4','Ears':'耳机版-4K.mov'}
def digest(p):
    a=hashlib.sha256()
    with p.open('rb') as f:
        for b in iter(lambda:f.read(8<<20),b''):a.update(b)
    return a.hexdigest()
def install(src,link):
    link.parent.mkdir(exist_ok=True,parents=True)
    if link.is_symlink():raise ValueError(link)
    if link.is_file():
        if link.stat().st_size!=src.stat().st_size:raise ValueError(link)
        return
    tmp=link.with_suffix(link.suffix+'.new')
    assert not tmp.exists()
    sp.run(['/bin/cp','-c',src,tmp],check=True)
    tmp.replace(link)
    print('Staged',link,flush=True)
def assemble(early=False):
    for k,name in video.items():
        if early and k in ('Vertical','Phone','Circle','CircleHD','Ears'):continue
        stem='Yideng_'+k
        p=delivery/(stem+Path(name).suffix)
        data=json.loads((log/(stem+'.probe.json')).read_text())
        assert p.stat().st_size==int(data['format']['size'])
        assert (log/(stem+'.sha256')).is_file()
        install(p,out/('中元·一灯归-'+name))
    stills=delivery/'stills'
    records=json.loads((stills/'catalog.json').read_text())
    assert len(records)==26
    for x in records:
        src=stills/x['file']
        assert src.stat().st_size==x['bytes']
        install(src,out/('剧照' if 1<=x['id']<=24 else '')/x['name'])
    for key,name in [('stereo','电影混音-立体声'),('surround','电影混音-5.1'),('trailer','预告混音'),('poster','动态海报混音')]:
        install(delivery/'music'/(key+'.wav'),out/'原声'/('一灯归-'+name+'.wav'))
    if not early:
        install(delivery/'music/ears.wav',out/'原声/一灯归-耳机空间混音.wav')
        install(delivery/'music/sky.wav',out/'原声/一灯归-两界同天.wav')
        install(delivery/'Confluence_8K.png',out/'剧照/两界同天-8K.png')
def verify(folder,checkfile):
    records=(folder/checkfile).read_text().splitlines()
    total=0
    for text in records:
        value,name=text.split('  ',1)
        p=folder/name
        assert p.is_file() and not p.is_symlink() and p.resolve().is_relative_to(folder.resolve())
        assert digest(p)==value,p
        total+=p.stat().st_size
    print('SHA-256 PASS',folder,len(records),'files',total,'bytes',flush=True)
if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('--early',action='store_true')
    parser.add_argument('--check',action='store_true')
    args=parser.parse_args()
    assemble(args.early)
    if args.check:
        verify(out,'文件校验.sha256')
        verify(Path('.'),'production/source.sha256')
