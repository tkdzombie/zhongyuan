"""Build the native interactive scene viewer. Apple system frameworks only."""
from pathlib import Path
import argparse,json,subprocess as sp,shutil,sys,os,plistlib,hashlib
R=Path(__file__).resolve().parents[2]
os.chdir(R)
sys.path.insert(0,str(R/'src'))
from workshop.prep import install_passes
LABEL='一灯归 · 三维片场'
CACHE=R/'cache/stage-viewer'
OUT=R/'delivery'
APP=OUT/(LABEL+'.app')
def makebook(dest):
    p=json.loads((R/'src/finish/plan.json').read_text())
    selected={'A03':349,'B03':1260,'C01':1963,'C04':2295,'D05':3242,'E01':3947,'H07':7392,'H09':7616,'I07':8270,'J13':9406,'J14':9461,'K03':9915,'L08':11476}
    for s in p['shots']:
        s['chapter']=s['start']//960
        s['group']=0
        s['hero']=selected.get(s['shot'],s['start']+s['length']//2)
        assert s['start']<=s['hero']<s['start']+s['length'],s
    p['shots']+= [dict(shot='R01',start=0,length=480,chapter=12,hero=342,group=1,name='两界同天'),
                  dict(shot='P01',start=0,length=360,chapter=13,hero=302,group=2,name='河灯长明')]
    p['chapters']+=['两界同天','动态海报']
    (dest/'scene.json').write_text(json.dumps(p,ensure_ascii=False,indent=1))
def stage(app,rig=False):
    root=app/'Contents'
    resources=root/'Resources'
    shader=resources/'src/render'
    exe=root/'MacOS/Yideng'
    shader.mkdir(parents=True,exist_ok=True);exe.parent.mkdir(parents=True,exist_ok=True)
    info=dict(CFBundleDevelopmentRegion='zh_CN',CFBundleExecutable='Yideng',CFBundleDisplayName=LABEL,
        CFBundleName='一灯归',CFBundleIdentifier='film.yideng.metaldesk',CFBundlePackageType='APPL',
        CFBundleShortVersionString='1.0',CFBundleVersion='1',CFBundleInfoDictionaryVersion='6.0',
        NSHighResolutionCapable=True,NSPrincipalClass='NSApplication',LSMinimumSystemVersion='14.0',
        LSApplicationCategoryType='public.app-category.graphics-design',CFBundleIconFile='Yideng.icns',
        NSHumanReadableCopyright='中元 · 一灯归   三维片场')
    (root/'Info.plist').write_bytes(plistlib.dumps(info))
    makebook(resources)
    for fn in ('common.h','core.metal','grade.metal','river.metal'):
        shutil.copy2(R/'src/render'/fn,shader/fn)
    install_passes(shader)
    # The shot's photographic exposure is isolated from geometry passes.
    grade=shader/'grade.metal'
    grade.write_text(grade.read_text().replace('eval*exp(-.097f*r2)','eval*g.key.w*exp(-.097f*r2)'))
    for folder in ('art','detail','geo','material'):
        src=R/'assets'/folder
        for path in src.rglob('*'):
            if not path.is_file() or path.name.startswith('.') or path.suffix.lower() not in ('.png','.bin','.jpg'):continue
            dst=resources/path.relative_to(R)
            dst.parent.mkdir(exist_ok=True,parents=True)
            if not dst.exists() or path.stat().st_mtime_ns!=dst.stat().st_mtime_ns:
                shutil.copy2(path,dst)
    opts=['clang++','-std=c++20','-arch','arm64','-mmacosx-version-min=14.0','-O2','-ffast-math','-fobjc-arc',
          '-Wno-deprecated-declarations','-Wno-deprecated-anon-enum-enum-conversion','-Wno-missing-braces','-Wno-c++11-narrowing']
    if rig:opts+=['-DRIG_ONLY']
    for lib in 'Cocoa UniformTypeIdentifiers CoreGraphics ImageIO Metal Accelerate AVFoundation CoreVideo CoreMedia'.split():opts+=['-framework',lib]
    sp.run(opts+['src/exhibit/desk.mm','-o',exe],check=True)
    return exe,resources
def theme(resources,exe):
    audio=resources/'sound'
    audio.mkdir(exist_ok=True)
    for name,root,backup in [('feature','电影混音-立体声',None),('sky','两界同天','sky'),('poster','动态海报混音','poster')]:
        primary=R/'film/原声'/('一灯归-'+root+'.wav')
        if not primary.exists() and backup:primary=R/'cache/workshop'/(backup+'.wav')
        target=audio/(name+'.wav')
        if primary.is_file():shutil.copy2(primary,target)
        elif target.is_file():target.unlink()
    folder=CACHE/'Yideng.iconset'
    folder.mkdir(exist_ok=True)
    sp.run([exe,'--icons',folder],check=True)
    sp.run(['iconutil','-c','icns',folder,'-o',resources/'Yideng.icns'],check=True)
def publish(app):
    OUT.mkdir(exist_ok=True,parents=True)
    if APP.exists() and not (APP/'Contents/MacOS/Yideng').is_file():raise RuntimeError(APP)
    if APP.exists():
        old=CACHE/'Old.app'
        if old.exists():shutil.rmtree(old)
        APP.rename(old)
    shutil.copytree(app,APP)
    sp.run(['codesign','--verify','--strict','--deep',APP],check=True)
    package=OUT/'一灯归-三维片场.zip'
    sp.run(['ditto','-c','-k','--keepParent','--norsrc',APP,package],check=True)
    with package.open('rb') as fp:
        h=hashlib.sha256()
        while chunk:=fp.read(8<<20):h.update(chunk)
    package.with_suffix('.sha256').write_text(h.hexdigest()+'  '+package.name+chr(10))
    print(package,package.stat().st_size,h.hexdigest(),flush=True)
def main():
    p=argparse.ArgumentParser()
    p.add_argument('--rig',action='store_true')
    p.add_argument('--cards',action='store_true')
    p.add_argument('--publish',action='store_true')
    a=p.parse_args()
    CACHE.mkdir(exist_ok=True,parents=True)
    app=CACHE/'Stage.app'
    exe,res=stage(app,a.rig)
    deck=res/'cards'
    deck.mkdir(exist_ok=True)
    if a.cards or len(list(deck.glob('*.png')))!=123:sp.run([exe,'--cards',deck],check=True)
    if not a.rig:
        theme(res,exe)
    sp.run(['codesign','--force','--sign','-',app],check=True)
    sp.run(['codesign','--verify','--strict','--deep',app],check=True)
    if a.publish and not a.rig:publish(app)
    print(exe,flush=True)
if __name__=='__main__':main()
