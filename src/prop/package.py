"""Author the production lotus with the original 3-D geometry and portable, still materials."""
from paper import R,D,T,chart
from pathlib import Path
import numpy as np
import shutil,subprocess as sp
from io import StringIO
OUT=R/'film/三维道具'
STEM='一灯归-朱砂鹤与莲灯'
BASE='/Lotus/Looks/'
def vector(g):
    return '('+', '.join('%.8g'%x for x in g)+')'
def field(arr):
    fmt='('+','.join(['%.8g']*arr.shape[1])+')'
    return '['+','.join(fmt%tuple(r) for r in arr)+']'
def surface(name,a,m):
    path=BASE+name
    texture=(T/(name+'.png')).exists()
    fire=name=='Fire'
    silk=name.startswith('Silk')
    print(f'''        def Material "{name}" {{
            token outputs:surface.connect = <{path}/Paint.outputs:surface>
            def Shader "Paint" {{
                uniform token info:id = "UsdPreviewSurface"
                float inputs:roughness = {a["rough"]}
                float inputs:metallic = {a["metal"]}''',file=m)
    setmap=lambda ch,node: print(f'                color3f inputs:{ch}.connect = <{path}/{node}.outputs:rgb>',file=m)
    if texture:setmap('diffuseColor','Pigment')
    else:print('                color3f inputs:diffuseColor = '+vector(a['tint']),file=m)
    if silk:setmap('emissiveColor','Transmitted')
    elif fire:setmap('emissiveColor','Pigment')
    elif a['glow']>0:
        print('                color3f inputs:emissiveColor = '+vector(a['tint']*min(.82,a['glow'])*(.392 if texture else 1)),file=m)
    print('''                token outputs:surface
            }''',file=m)
    if texture:
        print('''            def Shader "UV" {
                uniform token info:id = "UsdPrimvarReader_float2"
                string inputs:varname = "st"
                float2 outputs:result
            }''',file=m)
        for node,key in [('Pigment',name)]+([('Transmitted',name+'Light')] if silk else []):
            print(f'''            def Shader "{node}" {{
                uniform token info:id = "UsdUVTexture"
                asset inputs:file = @Maps/{key}.png@
                token inputs:sourceColorSpace = "sRGB"
                float2 inputs:st.connect = <{path}/UV.outputs:result>
                token inputs:wrapS = "clamp"
                token inputs:wrapT = "clamp"
                float3 outputs:rgb
            }}''',file=m)
    print('        }',file=m)
def read(name):
    buf=np.fromfile(D/(name+'.v'),'<f4').reshape(-1,8)
    idx=np.fromfile(D/(name+'.i'),'<u4').reshape(-1,3)
    assert np.all(np.isfinite(buf)) and idx.max()<len(buf)
    assert np.max(abs(np.linalg.norm(buf[:,4:7],axis=1)-1))<.001
    # The GPU uses a closed strip including collapsed faces at sphere poles.
    xyz=buf[idx,:3].astype('d')
    N=np.cross(xyz[:,1]-xyz[:,0],xyz[:,2]-xyz[:,0])
    G=buf[idx,4:7].mean(axis=1)
    keep=np.linalg.norm(N,axis=1)>1.e-13
    idx=idx[keep]
    reverse=np.sum(G*N,axis=1)[keep]<0
    idx[reverse]=idx[reverse,::-1]
    used,remap=np.unique(idx.reshape(-1),return_inverse=True)
    return np.ascontiguousarray(buf[used]),remap.reshape(-1,3).astype('u4')
def emit(name,buf,idx,m):
    P=buf[:,:3]
    uv=buf[:,[3,7]]
    uv[:,1]=1-uv[:,1]
    print(f'''    def Mesh "{name}" (
        prepend apiSchemas = ["MaterialBindingAPI"]
    )
    {{
        rel material:binding = <{BASE}{name}>
        uniform bool doubleSided = true
        uniform token subdivisionScheme = "none"
        float3[] extent = {field(np.array([P.min(axis=0),P.max(axis=0)]))}
        point3f[] points = {field(P)}
        int[] faceVertexCounts = [{','.join(['3']*len(idx))}]
        int[] faceVertexIndices = [{','.join(map(str,idx.flatten().tolist()))}]
        normal3f[] normals = {field(buf[:,4:7])} (
            interpolation = "vertex"
        )
        texCoord2f[] primvars:st = {field(uv)} (
            interpolation = "vertex"
        )
    }}''',file=m)
def pack():
    props=chart()
    OUT.mkdir(exist_ok=True,parents=True)
    total=n=0
    high=[];low=[]
    with open(D/'Lotus.usda','w')as m:
        print('''#usda 1.0
(
    defaultPrim = "Lotus"
    metersPerUnit = 1
    upAxis = "Y"
)

def Xform "Lotus" (kind = "component") {
    def Scope "Looks" {''',file=m)
        for name,a in props.items():surface(name,a,m)
        print('    }',file=m)
        for name in props:
            buf,idx=read(name)
            emit(name,buf,idx,m)
            high.append(buf[:,:3].max(axis=0))
            low.append(buf[:,:3].min(axis=0))
            n+=len(buf);total+=len(idx)
            print(name,len(buf),len(idx))
        print('}',file=m)
    print('bbox (cm)',100.*(np.max(high,axis=0)-np.min(low,axis=0)))
    print('total',n,'vertices',total,'triangles',sum(a['count'] for a in props.values()),'instances')
    def run(*a):sp.run(a,cwd=D,check=True)
    run('usdcat','Lotus.usda','-o','Lotus.usdc')
    (D/'Lotus.usdz').unlink(missing_ok=True)
    run('usdzip','Lotus.usdz','Lotus.usdc',*sorted(str(p.relative_to(D)) for p in T.glob('*.png')))
    run('usdchecker','--arkit','Lotus.usdz')
    shutil.copyfile(D/'Lotus.usdz',OUT/(STEM+'.usdz'))
if __name__=='__main__':pack()
