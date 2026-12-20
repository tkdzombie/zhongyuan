"""Build a smooth, closed-shading face asset from the CC0 base bust."""
from pathlib import Path
import trimesh as tm, numpy as np
from scipy import sparse
import struct
root=Path('assets/geo')
mesh=tm.load(root/'head.glb').to_geometry()
mesh.visual.material.baseColorTexture.save(root/'head.png')
p=np.array(mesh.vertices); f=np.array(mesh.faces); u=np.array(mesh.visual.uv); u[:,1]=1-u[:,1]
def weld(p):
 _,ix,lookup=np.unique(np.round(p,5),return_index=True,return_inverse=True,axis=0)
 return p[ix],lookup.reshape(-1)
def smooth(p,f,it):
 v,ids=weld(p)
 h=tm.Trimesh(vertices=v,faces=ids[f],process=False)
 M=tm.smoothing.laplacian_calculation(h,equal_weight=False)
 for i in range(it): v+= (.49 if i%2==0 else -.51)*(M@v-v)
 return v[ids]
# Smooth across UV island boundaries and subdivide.
p=smooth(p,f,6)
for k in range(2):
 pu,f=tm.remesh.subdivide(np.hstack([p,u]),f)
 p=smooth(pu[:,:3],f,8); u=pu[:,3:]
v,ids=weld(p)
h=tm.Trimesh(vertices=v,faces=ids[f],process=False)
n=h.vertex_normals[ids]
print(h,len(p),np.mean(np.sum(p*n,axis=1)))
with (root/'goddess.bin').open('wb') as out:
 out.write(struct.pack('II',len(p),len(f)*3))
 out.write(np.column_stack((p,u[:,0],n,u[:,1])).astype('f4').tobytes())
 out.write(f.astype('u4').tobytes())
