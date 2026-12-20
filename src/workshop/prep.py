"""Make an isolated Metal project. Captured shots, meshes and material inputs are read-only."""
from pathlib import Path
import shutil,sys,os,re
ROOT=Path(__file__).resolve().parents[2]
HERE=Path(__file__).resolve().parent
def rewrite(directory,fn,a,b,n=1):
    f=directory/fn
    s=f.read_text()
    assert s.count(a)>=n,a
    f.write_text(s.replace(a,b,n))
def prepare(name='all'):
    dest=ROOT/'cache'/'workshop'/name
    src=ROOT/'src'/'render' if name=='all' else ROOT/'production'/'reels'/name
    dst=dest/'src'/'render'
    dst.mkdir(parents=True,exist_ok=True)
    for obj in src.iterdir():
        if obj.suffix not in ('.h','.metal','.mm'):continue
        shutil.copy2(obj,dst/obj.name)
    for f in ['cache','assets','bin']:
        link=dest/f
        if not link.exists():link.symlink_to(ROOT/f)
    (dest/'test').mkdir(exist_ok=True)
    install_passes(dst)
    return dest

def install_passes(dst):
    # Inject an additional geometry-only fragment path before material evaluation.
    rewrite(dst,'core.metal','fragment half4 mainFrag(VOut i[[stage_in]],','fragment half4 mainFrag(VOut i[[stage_in]],float3 faceCoord[[barycentric_coord]],')
    expr=(HERE/'geometry.metal').read_text().replace('sq3(dfdx(faceCoord))+sq3(dfdy(faceCoord))','dfdx(faceCoord)*dfdx(faceCoord)+dfdy(faceCoord)*dfdy(faceCoord)')
    # Earlier reels do not contain declarations for the late costumes and gilding.
    ids=(dst/'common.h').read_text().split('enum ModelID')[1].split('};')[0]
    exists=set(re.findall(r'\b[A-Za-z_]\w*\b',ids))
    rule=r'if\(k==Rice(?:\|\|k==[A-Za-z]+)+\)'
    old=re.search(rule,expr).group(0)
    kept=[key for key in re.findall(r'k==([A-Za-z]+)',old) if key in exists]
    assert 'Rice' in kept
    expr=expr.replace(old,'if('+'||'.join('k=='+key for key in kept)+')')
    marker='    float seed=i.info.y,t=g.cam.w;'
    rewrite(dst,'core.metal',marker,expr+marker)
    rewrite(dst,'core.metal','    if(g.mode>0)return half4','    if(g.mode>=3)return half4(half3((.014+.037*(1.-v.uv.y))*float3(.61,.83,1.12)),0.h);\n    if(g.mode>0)return half4')
    if 'if(g.mode==2)c=.56*mir' in (dst/'river.metal').read_text():
        rewrite(dst,'river.metal','if(g.mode==2)c=.56*mir','if(g.mode>=3)c=.57*mir+float3(.043,.054,.061);\n        if(g.mode==2)c=.56*mir')
    rewrite(dst,'river.metal','if(g.mode==2)c=.68*refl','if(g.mode>=3)c=.576*refl+float3(.064,.081,.097)*(.71+.51*dot(n,normalize(float3(-.44,.25,.74))));\n    if(g.mode==2)c=.68*refl')
    rewrite(dst,'grade.metal','    float2 shift=coord','''    if(g.mode>=3){
        float3 c=source.sample(softS,st).rgb;
        float3 eval=g.mode==3?powr(saturate(c*1.648f),float3(.579)):eotf(saturate(c*(g.mode==4?1.3f:1.f)));
        out.write(float4(saturate(eval*exp(-.097f*r2)),1.),id);return;
    }
    float2 shift=coord''')

if __name__=='__main__':
    for name in sys.argv[1:] or ['all']:print(prepare(name))
