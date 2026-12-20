"""Portable glTF2 version from the identical frozen surface batches. PNGs embedded."""
from package import OUT,STEM,chart,read,D,T
from pathlib import Path
import numpy as np
import json,struct,os

def seal():
    OUT.mkdir(parents=True,exist_ok=True)
    props=chart()
    g={'asset':{'generator':'Yideng | C01 Frame 1963','version':'2.0'},
       'scene':0,'scenes':[{'name':'Lotus','nodes':[0]}],
       'nodes':[{'name':'Lotus','children':[]}],'meshes':[],'materials':[],
       'samplers':[{'minFilter':9987,'magFilter':9729,'wrapS':33071,'wrapT':33071}],
       'textures':[],'images':[],'accessors':[],'bufferViews':[]}
    def add(key,v):
        g[key].append(v)
        return len(g[key])-1
    data=bytearray()
    def view(a,target=None):
        offset=len(data); data.extend(a)
        data.extend(bytes((-len(data))%4))
        attrs=dict(buffer=0,byteOffset=offset,byteLength=len(a))
        if target:attrs['target']=target
        return add('bufferViews',attrs)
    def accessor(buf,index=False,bounds=False):
        arr=np.ascontiguousarray(buf)
        record=dict(bufferView=view(arr.tobytes(),34963 if index else 34962),
            count=len(arr),componentType=(5123 if index else 5126),
            type=('SCALAR' if index else 'VEC'+str(arr.shape[1])))
        if bounds:record.update(min=arr.min(axis=0).tolist(),max=arr.max(axis=0).tolist())
        return add('accessors',record)
    maps={}
    def mapped(k):
        if k not in maps:
            raw=(T/(k+'.png')).read_bytes()
            key=add('images',dict(name=k,bufferView=view(raw),mimeType='image/png'))
            maps[k]=add('textures',dict(sampler=0,source=key))
        return {'index':maps[k]}
    for name,s in props.items():
        buf,idx=read(name)
        assert idx.max()<65535
        uv=buf[:,[3,7]]
        att=dict(POSITION=accessor(buf[:,:3],bounds=True),NORMAL=accessor(buf[:,4:7]))
        shade={'metallicFactor':s['metal'],'roughnessFactor':s['rough']}
        mat=dict(name=name,doubleSided=True,pbrMetallicRoughness=shade)
        texture=(T/(name+'.png')).exists()
        if texture:
            att['TEXCOORD_0']=accessor(uv)
            shade['baseColorTexture']=mapped(name)
        else:shade['baseColorFactor']=[*s['tint'].tolist(),1.]
        if name.startswith('Silk') or name=='Fire':
            mat['emissiveTexture']=mapped(name+'Light' if name.startswith('Silk') else name)
            mat['emissiveFactor']=[1.,1.,1.]
        elif s['glow']>0:mat['emissiveFactor']=(s['tint']*min(.82,s['glow'])*(.392 if texture else 1)).tolist()
        mid=add('materials',mat)
        geo=add('meshes',dict(name=name,primitives=[dict(attributes=att,indices=accessor(idx.ravel().astype('<u2'),True),material=mid)]))
        ix=add('nodes',dict(name=name,mesh=geo,extras={'instances':s['count']}))
        g['nodes'][0]['children'].append(ix)
    g['buffers']=[dict(byteLength=len(data))]
    info=json.dumps(g,ensure_ascii=False,separators=(',',':')).encode()
    info+=b' '*((-len(info))%4)
    packet=struct.pack('<4sIII4s',b'glTF',2,28+len(info)+len(data),len(info),b'JSON')+info+struct.pack('<I4s',len(data),b'BIN\0')+data
    out=OUT/(STEM+'.glb')
    out.write_bytes(packet)
    print('Wrote',out,len(packet))
    import trimesh
    scene=trimesh.load_scene(out,process=False)
    tri=sum(len(geom.faces) for geom in scene.geometry.values())
    print(len(scene.geometry),'geometries',tri,'triangles',scene.extents)
    assert len(scene.geometry)==18 and tri==243925
    assert np.allclose(scene.extents,[.3196629,.1783378,.3080023],atol=.000001)
if __name__=='__main__':seal()
