"""CC0 orchestral multisamples. Download only instruments used by this score."""
from concurrent.futures import ThreadPoolExecutor
import subprocess,os,sys,pathlib,urllib.parse,re,time
from pathlib import Path
from collections import Counter
import soundfile as sf
assets=Path('assets/score')
def ingest(x):
    repo,sha,slug,rel=x
    file=assets/slug/rel
    if file.exists() and file.stat().st_size>150: return
    url='https://raw.githubusercontent.com/'+repo+'/'+sha+'/'+urllib.parse.quote(rel)
    file.parent.mkdir(exist_ok=True,parents=True)
    tmp=file.with_suffix('.part')
    if subprocess.call(['curl','-fsSL','-m','100','--retry','2','--connect-timeout','15',url,'-o',str(tmp)])==0:
        if rel.lower().endswith('.wav'): sf.info(tmp)
        tmp.rename(file)
        print('ok',rel,flush=True)
    else: print('FAILED',url,flush=True)
def tasks():
    out=[]
    for repo,slug in [('sfzinstruments/aliexpress-erhu','erhu'),('sgossner/VSCO-2-CE','vs')]:
        name=repo.split('/')[1]
        lfile=Path('src/score/'+slug+'.lst')
        if not lfile.exists():
            if not Path('cache/'+name).is_dir(): subprocess.check_call(['git','clone','--depth','1','--filter=blob:none','--no-checkout','https://github.com/'+repo+'.git','cache/'+name])
            l=subprocess.check_output(['git','-C','cache/'+name,'ls-tree','-r','--name-only','HEAD'],text=True).splitlines()
            gs=subprocess.check_output(['git','-C','cache/'+name,'rev-parse','HEAD'],text=True).strip()
            todo=[gs]
            for rel in l:
                r=rel.lower()
                if r=='license' or (slug=='erhu' and (r.endswith('.sfz') or r.startswith('samples/sus/') or r.startswith('samples/st/') or r.endswith('stac_rr1.wav'))): todo.append(rel);continue
                if slug=='erhu' or not r.endswith('.wav'): continue
                if (r.startswith('strings/') and 'solo violin' not in r and 'pizz' not in r) or (r.startswith('woodwinds/') and re.search('flute/(expvib|sus)|oboe/(vib|sus)|bassoon/sus',r)) or (r.startswith('brass/') and re.search('/(sus|stac)',r) and 'oldtrombone' not in r):
                    if not ('_v1_' in r and '/spic/' in r) and not ('_rr2' in r and 'stac' in r): todo.append(rel)
                elif (r.startswith('percussion/') and any(w in r for w in ['bdrum','belltree','anvil','logdrum','timpani','suscy','triangle6-hit_','glock/','claves'])) or re.search('ethnic/giant|varmetal/gong|varmetal/cymbals/clash|tenor_lower|nepalesebells|keys/upright nr1/.*_pp_rr1|misc 1/metal_hit|varwood/log_drum/slitdrum2|violin section/pizz/.*_rr1|cello section/pizzt/.*rr1',r): todo.append(rel)
            lfile.write_text('\n'.join(todo)+'\n')
        sha,*ls=lfile.read_text().splitlines()
        out+=[(repo,sha,slug,rel) for rel in ls]
    return out
if __name__=='__main__':
    jobs=tasks()
    print('total',len(jobs),flush=True)
    with ThreadPoolExecutor(max_workers=6) as tp:
        list(tp.map(ingest,jobs))
