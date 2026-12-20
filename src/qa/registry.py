"""Verify immutable sources and build the local archival register."""
from pathlib import Path
import sys, os, json, hashlib, time, re, csv, argparse
R=Path(__file__).resolve().parents[2]
sys.path.insert(0,str(R/'src'))
from replay import PLAN,configuration,shot_for
from timeline import fmt
os.chdir(R)
A=Path('production')

def digest(p):
    h=hashlib.sha256()
    with p.open('rb') as fp:
        while block:=fp.read(8<<20):h.update(block)
    return h.hexdigest()

def register(allow=False):
    rows=[]
    for i,k in enumerate(PLAN['reels']):
        src=A/'reels'/k; l=Path('log')/(k+'.log')
        if not (src/'main.mm').is_file() and allow:continue
        text=l.read_text()
        assert 'Apple M3 Ultra' in text and '3840x1608' in text and '[ 960/960]' in text
        m=re.search(r'Section (\d+) . version (\w+) . first (\d+) . n (\d+) . sm (\d+) . vol (\d+) . tex (\d+)',text)
        index,ver,start,n,sm,vol,tex=m.groups()
        assert int(index)==i and k==f'{i:02d}_{ver}' and int(start)==960*i
        assert configuration(i,'master')==(3840,1608,int(n),int(sm),int(vol),int(tex))
        seconds=float(re.search(r'complete 960 frames in ([\d.]+) sec',text)[1])
        counts=[float(z) for z in re.findall(r'([.\d]+) Mtri',text)]
        objs=[float(z) for z in re.findall(r'([.\d]+)k obj',text)]
        hashes={f.name:digest(f) for f in sorted(src.iterdir()) if f.suffix in ['.metal','.h','.mm']}
        pinned=Path('cache/pinned')/k
        if pinned.exists():
            for name,h in hashes.items():
                if (pinned/name).is_file():assert digest(pinned/name)==h
        review=Path('test')/(k+'.mp4')
        row=dict(name=PLAN['chapters'][i],letter=chr(65+i),id=k,fps=24,start=int(start),count=960,
            bpm=PLAN['bpm'][i],raster=[3840,1608],samples=int(n),shadow=int(sm),volume=int(vol),material=int(tex),
            device='Apple M3 Ultra',wall_seconds=seconds,
            logged_max_Mtri=max(counts),logged_max_instances_k=max(objs),review_hash=digest(review),sources=hashes)
        rows.append(row)
        print(k,seconds,max(counts),max(objs),len(hashes))
    print('Total',len(rows),'reels',sum(r['wall_seconds']for r in rows),'seconds',sum(r['samples']*960 for r in rows),'shutter samples')
    if allow:return
    assert len(rows)==12
    js=dict(programme=PLAN['meta']['title'],duration=480,shots=len(PLAN['shots']),frames=11520,reels=rows)
    (A/'capture.json').write_text(json.dumps(js,indent=2,ensure_ascii=False))
    with (Path('doc')/'渲染记录.csv').open('w',encoding='utf-8-sig',newline='') as fp:
        writer=csv.writer(fp)
        writer.writerow(['分卷','版本','章名','起始时码','镜头数','每帧采样','阴影图边长','体积步数','单卷渲染秒数','日志最高三角面数（百万）','日志最高实例数（千）'])
        for i,r in enumerate(rows):
            writer.writerow([r['letter'],r['id'],r['name'],fmt(i*960),len([s for s in PLAN['shots'] if i*960<=s['start']<(i+1)*960]),
             r['samples'],r['shadow'],r['volume'],r['wall_seconds'],r['logged_max_Mtri'],r['logged_max_instances_k']])
def freeze():
    roots=[Path(n) for n in ('assets','src','doc','output/pdf')]+[A]
    db=A/'source.sha256'
    files=sorted(p for root in roots for p in root.rglob('*') if p.is_file() and p!=db and not p.name.startswith('.') and '__pycache__' not in p.parts and p.suffix not in ['.pyc','.tmp'] and str(p)!='src/studio')
    values=[digest(p)+'  '+p.as_posix()+'\n' for p in files]
    db.write_text(''.join(values))
    print('Sources',len(files),'files',sum(p.stat().st_size for p in files),'bytes')
if __name__=='__main__':
    ap=argparse.ArgumentParser()
    ap.add_argument('--test',action='store_true')
    ap.add_argument('--freeze',action='store_true')
    args=ap.parse_args()
    register(args.test)
    if args.freeze:freeze()
