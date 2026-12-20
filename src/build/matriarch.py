"""Resculpt the head to a clay effigy. The eyelids, contour and swept-back
hair are modelled here; mineral pigments are evaluated on the GPU."""
import numpy as np, trimesh as tm
from pathlib import Path
import struct
root=Path('assets/geo')
with open(root/'goddess.bin','rb') as src:
 n,i=np.fromfile(src,'<u4',2)
 buf=np.fromfile(src,'<f4',n*8).reshape(n,8)
 f=np.fromfile(src,'<u4',i).reshape(i//3,3)
p=buf[:,:3].astype(float)
_,ids,inv=np.unique(np.round(p,5),return_index=True,return_inverse=True,axis=0)
inv=inv.reshape(-1);p=p[ids]
def span(q,a,b):
 x=np.clip((q-a)/(b-a),0.,1.)
 return x*x*(3.-2.*x)
def spot(q,m,s):return np.exp(-((q-m)/s)**2)
def eye(q):
 x,y,z=q.T
 x=np.abs(x)
 return y-(.216+.734*(x-.156)**2-.011*spot(x,.166,.067))
x,y,z=p.T.copy();a=abs(x)
fac=span(z,.28,.408)
mask=fac*spot(a,.19,.104)*spot(y,.24,.139)
p[:,2]+=mask*(.033*spot(y,.236,.067)-.004*spot(eye(p),0,.007)-.0019*spot(eye(p),.057,.004))
p[:,0]*=1-.089*spot(y,-.01,.105)*spot(a,0,.121)*fac
p[:,2]-=.024*spot(y,.04,.122)*spot(a,0,.115)*fac
p[:,0]*=1+.042*spot(y,-.146,.127)*fac
p[:,1]+=.011*spot(y,-.133,.086)*spot(a,.143,.053)*fac
# Last 0.63 m of the bob is pulled away from the nape underneath the long hair knot.
hair=(1-span(y,-.31,.36))*np.maximum(span(a,.31,.447),span(-z,.19,.412))
p[:,2]-=.153*hair
p[:,0]*=1-.189*hair
p[:,1]+=.031*hair
P=tm.Trimesh(vertices=p,faces=inv[f],process=False)
normal=np.array(P.vertex_normals)
buf[:,:3]=p[inv]
buf[:,4:7]=normal[inv]
for it in range(2):
 name=['matriarch','smallhead'][it]
 if it==1:
  # UV-preserving decimation is performed in head.py instead if needed.
  break
 with open(root/(name+'.bin'),'wb') as dst:
  dst.write(struct.pack('<II',n,i))
  buf.tofile(dst);f.tofile(dst)
print(len(p),'points,',len(f),'triangles')
