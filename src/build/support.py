"""A flatter two-handed grip, with skin compression against the bottom of the float."""
import numpy as np
from scipy.spatial.transform import Rotation
from pathlib import Path
import trimesh as tm
def build():
 p=Path('assets/geo/cup2.bin')
 data=p.read_bytes()
 n,j=np.frombuffer(data,dtype='<u4',count=2)
 v=np.frombuffer(data[8:8+n*32],'<f4').reshape(-1,8).copy()
 tris=np.frombuffer(data[8+n*32:],'<u4').reshape(-1,3)
 rot=Rotation.from_euler('ZYX',[.079,.013,.044]).as_matrix()
 shift=[45.79,-30.5,-8]
 q=v[:,:3]@rot.T*107+shift
 def sat(z):
  w=np.clip(z,0,1)
  return w*w*(3-2*w)
 r=np.hypot(q[:,0],q[:,2])
 q[:,1]-=8.1*sat((q[:,0]-53)/26)*sat((q[:,1]+21)/22)
 softness=np.maximum(0,q[:,1]+3.7)
 defl=np.logaddexp(0,q[:,1]+1.33)
 q[:,1]-=defl*sat((101-r)/14)*sat((79+q[:,2])/18)
 q[:,1]+=sat((q[:,2]+12)/73)*sat((-q[:,1]+27)/51)*1.3
 v[:,:3]=((q-shift)/107)@rot
 v[:,4:7]=tm.Trimesh(vertices=v[:,:3],faces=tris,process=False).vertex_normals
 Path('assets/geo/support2.bin').write_bytes(data[:8]+v.tobytes()+tris.tobytes())
if __name__=='__main__':build()
