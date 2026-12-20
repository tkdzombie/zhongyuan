"""Distributable renderer and sound project, independent of this machine's SSH profile."""
from registry import R,A,digest,Path
from zipfile import ZipFile,ZIP_STORED,ZIP_DEFLATED
import subprocess as sp
import argparse,hashlib,sys,os,shutil,tempfile,struct,json
LABEL='Yideng'
def hashes():
    values={}
    for row in (A/'source.sha256').read_text().splitlines():
        h,path=row.split('  ',1)
        assert len(h)==64 and not Path(path).is_absolute() and '..' not in Path(path).parts
        assert path.startswith(('src/','assets/','production/','doc/','output/pdf/')) and path!='src/studio'
        assert not Path(path).is_symlink()
        values[path]=h
    values['production/source.sha256']=digest(A/'source.sha256')
    return values
def readme():
    # Local copy lives in doc/. The archive opens at the root one directory above it.
    text=Path('doc/独立重渲.md').read_text()
    return text.replace('](./','](doc/').replace('](../output/','](output/').encode()
def pack(dest,expected):
    leaf=dest.with_suffix('.building.zip')
    with ZipFile(leaf,'w',ZIP_DEFLATED,compresslevel=4) as archive:
        archive.writestr(LABEL+'/README.md',readme())
        for p in expected:
            kind=ZIP_STORED if Path(p).suffix.lower() in ('.jpg','.jpeg','.png','.webp','.flac','.xz') else ZIP_DEFLATED
            archive.write(p,LABEL+'/'+p,compress_type=kind)
    print('Created',leaf.stat().st_size,'bytes',len(expected)+1,'members',flush=True)
    return leaf
def verify(leaf,expected,project):
    with ZipFile(leaf) as archive:
        wanted={LABEL+'/'+k:h for k,h in expected.items()}
        wanted[LABEL+'/README.md']=hashlib.sha256(readme()).hexdigest()
        assert sorted(archive.namelist())==sorted(wanted)
        for node in archive.infolist():
            p=node.filename
            if project:
                path=Path(archive.extract(node,project))
                assert path.resolve().is_relative_to(project)
                fingerprint=digest(path)
                if (node.external_attr>>16)&0o111:path.chmod(0o755)
            else:
                with archive.open(p) as source:fingerprint=hashlib.file_digest(source,'sha256').hexdigest()
            assert fingerprint==wanted[p],p
    print('All archive paths and SHA-256 match',flush=True)
def trial(leaf,expected):
    with tempfile.TemporaryDirectory(prefix='fresh-project-',dir=R/'cache') as folder:
        project=Path(folder).resolve()
        verify(leaf,expected,project)
        base=project/LABEL
        import re,urllib.parse
        for href in re.findall(r'\]\(([^)]+)\)',(base/'README.md').read_text()):
            assert (base/urllib.parse.unquote(href)).is_file(),href
        for mode,size,w,h in [('wire','draft',960,402),('color','look',1920,804)]:
            dst=base/'test'/(mode+'.png')
            sp.run([sys.executable,'src/replay.py','9915','--quality',size,'--mode',mode,'--output',dst],cwd=base,check=True)
            with dst.open('rb') as f:info=f.read(29)
            assert struct.unpack('>IIBB',info[16:26])==(w,h,16,2)
            assert dst.stat().st_size>w*h/4
            proof=R/'test'/('source-check-'+mode+'.png')
            shutil.copyfile(dst,proof)
            print(mode,digest(dst),flush=True)
def main():
    ap=argparse.ArgumentParser()
    ap.add_argument('--preflight',action='store_true')
    ap.add_argument('--replay',action='store_true')
    a=ap.parse_args()
    folder=R/('cache' if a.preflight else 'delivery')
    folder.mkdir(parents=True,exist_ok=True)
    dest=folder/('source-rehearsal.zip' if a.preflight else '一灯归-源工程.zip')
    known=hashes()
    leaf=pack(dest,known)
    if a.replay:trial(leaf,known)
    else:verify(leaf,known,None)
    leaf.replace(dest)
    value=digest(dest)
    dest.with_suffix('.sha256').write_text(value+'  '+dest.name+'\n')
    print('Verified',dest,value,flush=True)
if __name__=='__main__':main()
