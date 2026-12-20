"""Prepare small CC0 base sculptures. Keep every seam continuous after refining."""
import trimesh as tm, numpy as np,struct
from pathlib import Path
root=Path('assets/geo')
def mesh_load(name):
 m=tm.load(root/(name+'.glb')).to_geometry()
 if hasattr(m.visual,'uv') and m.visual.uv is not None:
  u=np.array(m.visual.uv);u[:,1]=1-u[:,1]
  if m.visual.material.baseColorTexture:m.visual.material.baseColorTexture.save(root/(name+'.png'))
 else:u=np.zeros((len(m.vertices),2))
 return np.array(m.vertices),np.array(m.faces),u
def weld(p):
 _,ix,ids=np.unique(np.round(p,5),axis=0,return_inverse=True,return_index=True)
 return p[ix],ids.reshape(-1)
def prepare(p,f,u,smooth,subd,name):
 for j in range(subd+1):
  v,ids=weld(p)
  h=tm.Trimesh(vertices=v,faces=ids[f],process=False)
  if smooth:
   L=tm.smoothing.laplacian_calculation(h,equal_weight=True)
   for i in range(smooth):v+= (.47 if i%2==0 else -.49)*(L@v-v)
   p=v[ids]
  if j!=subd:
   q,f=tm.remesh.subdivide(np.column_stack([p,u]),f);p,u=q[:,:3],q[:,3:]
 h.vertices=v
 n=h.vertex_normals[ids]
 print(name,len(p),len(f),np.round(p.min(axis=0),3),np.round(p.max(axis=0),3))
 with (root/(name+'.bin')).open('wb') as out:
  out.write(struct.pack('II',len(p),len(f)*3))
  out.write(np.column_stack((p,u[:,0],n,u[:,1])).astype('f4').tobytes())
  out.write(f.astype('u4').tobytes())
def trim(p,f,u,keep):
 f=f[keep[f].all(axis=1)]
 ix,ids=np.unique(f,return_inverse=True)
 return p[ix],ids.reshape(-1,3),u[ix]
for a in ['bull','horse']:
 p,f,u=mesh_load(a)
 y=.119 if a=='bull' else .141
 p,f,u=trim(p,f,u,p[:,1]>y)
 p=(p-[0 if a=='bull' else -.017,y,-.052 if a=='bull' else .029])/(.43-y)
 prepare(p,f,u,6,1,a)
 prepare(p,f,u,4,0,a+'_lo')
p,f,u=mesh_load('lion')
p,f,u=trim(p,f,u,p[:,0]<0)
p=(p-[(p[:,0].min()+p[:,0].max())*.5,p[:,1].min(),0])/np.ptp(p[:,1])
u=p[:,[0,1]]+p[:,2:3]*.37
prepare(p,f,u,0,0,'lion')
