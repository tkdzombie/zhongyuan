"""Assemble an offline WebGL companion. No local server and no external requests."""
from package import OUT,STEM,D,R
import json,base64
from pathlib import Path
HERE=Path(__file__).resolve().parent
def embed(p):return base64.b64encode(p.read_bytes()).decode('ascii')
def build():
    text=(HERE/'view.html').read_text()
    parts={'glb':embed(OUT/(STEM+'.glb')),'shade':embed(D/'shade.bin'),'panorama':embed(R/'cache/lamps/river.webp'),
        'program':json.dumps({p.name:p.read_text() for p in sorted((HERE/'gl').glob('*')) if p.suffix in ['.vert','.frag']})}
    for file in ('view.css','view.js'):parts[file]=(HERE/file).read_text()
    for name,string in parts.items():
        text=text.replace('@@'+name+'@@',string)
    assert '@@' not in text
    out=OUT/'一灯归 · 灯河.html'
    out.write_text(text)
    print(out,out.stat().st_size)
if __name__=='__main__':build()
