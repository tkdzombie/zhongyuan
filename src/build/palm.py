"""Anatomical base for the earth goddess, joint space fitted to the offering pose."""
from pathlib import Path
import numpy as np, trimesh as tm, struct
from scipy.spatial.transform import Rotation
from collections import defaultdict
root=Path('assets/base')
P=[];groups=defaultdict(list)
for l in (root/'hm08.obj').read_text().splitlines():
 if l.startswith('v '):P.append([float(v) for v in l.split()[1:]])
 elif l.startswith('g '):group=l[2:]
 elif l.startswith('f '):groups[group].append([int(v.split('/')[0])-1 for v in l.split()[1:]])
P=np.array(P)
def joint(name):return np.mean(P[np.unique(np.array(groups['joint-l-'+name]).ravel())],0)
wrist=joint('hand')
bones=np.array([[joint(f'finger-{i}-{j}') for j in range(1,5)]for i in range(1,6)])
def unit(v):return v/np.linalg.norm(v)
z=unit(np.mean(bones[1:,0,:],axis=0)-wrist)
y=unit(np.cross(z,bones[4,0]-bones[1,0]))
x=np.cross(y,z)
M=np.stack([x,y,z],1)
J=(bones-wrist)@M
Q=(P-wrist)@M
import json
J[:,:,:2]*=-1;Q[:,:2]*=-1
weights=json.loads((root/'hm08_weights.json').read_text())['weights']
def subset(p):
 quads=np.array(groups['body'])
 keep=(Q[:,2]>-.61)&(Q[:,2]<2.53)&(np.abs(Q[:,0])<1.07)&(np.abs(Q[:,1])<.91)
 quads=quads[keep[quads].all(axis=1)]
 select,index=np.unique(quads,return_inverse=True)
 return p[select],index.reshape(-1,4)
def hand(pose):
 # Relative rotations in local anatomical coordinates, with the fingers pointing along Z.
 angles=[
    [(6,-3,-6),(-1,-16,2),(-8,-9,-2)],
    [(-7,-14,2),(-13,-2,0),(-8,0,0)],
    [(-8,-2,0),(-14,1,0),(-9,1,0)],
    [(-11,9,1),(-11,0,0),(-6,0,0)],
    [(-7,18,1),(-10,-2,0),(-4,-1,0)]
 ]
 if pose=='fall':
  angles=[[(11,-4,-6),(14,-8,-3),(-12,-2,-3)],[(-17,-3,2),(-27,-2,0),(-18,0,0)],[(-17,-1,1),(-31,0,0),(-21,0,0)],[(-15,5,1),(-26,-1,0),(-21,0,0)],[(-6,7,1),(-23,-1,0),(-24,1,0)]]
 d=np.zeros(Q.shape)
 for f in range(5):
  R=np.eye(3)
  old=J[f,0];now=old.copy()
  for k in range(3):
   R=R@Rotation.from_euler('xyz', angles[f][k],degrees=True).as_matrix()
   for id,w in weights[f'finger{f+1}-{k+1}.L']:
    d[id]+=w*(R@(Q[id]-old)+now-Q[id])
   now+=R@(J[f,k+1]-old);old=J[f,k+1]
 p=Q+d
 # Rotate the ulnar side slightly inward. Straighten the wrist inside the cuff.
 p[:,1]+=.117*np.minimum(p[:,0],0)**2*np.clip(p[:,2]*1.8,0,1)
 p[:,0]*=.956
 p[:,1]*=.929
 p[:,2]-=.813
 if pose=="cup":p[:,0]+= .034*np.clip((-.157-p[:,0])*8.,0,1)*np.clip((p[:,2]-.036)*3.41,0,1)
 return subset(p)
def subdivide(P,F):
 # Catmull-Clark limit approximation, including boundary creases.
 n=len(P)
 edges=np.stack([F,np.roll(F,-1,axis=1)],axis=2)
 E,lookup,count=np.unique(np.sort(edges.reshape(-1,2),1),axis=0,return_inverse=True,return_counts=True)
 lookup=lookup.reshape(-1,4)
 face=P[F].mean(axis=1)
 mid=P[E].mean(axis=1)
 face_on_edge=np.zeros_like(mid)
 for i in range(4):np.add.at(face_on_edge,lookup[:,i],face)
 epos=(2*mid+face_on_edge)/(2+count[:,None])
 epos[count==1]=mid[count==1]
 q=np.zeros_like(P);r=np.zeros_like(P)
 for i in range(4):np.add.at(q,F[:,i],face)
 for i in range(2):np.add.at(r,E[:,i],mid)
 h=np.bincount(F.ravel(),minlength=n)[:,None];h=np.maximum(1,h)
 verts=(q/h+2*r/h+P*(h-3))/h
 border=E[count==1]
 ix=np.unique(border.ravel())
 near=np.zeros_like(P)
 for i in range(2):np.add.at(near,border[:,i],P[border[:,1-i]])
 verts[ix]=P[ix]*.75+near[ix]*.125
 C=n+len(E)+np.arange(len(face))
 return np.vstack([verts,epos,face]),np.vstack([np.stack([F[:,i],n+lookup[:,i],C,n+lookup[:,i-1]],1)for i in range(4)])
def export(p,f,name):
 t=np.vstack([f[:,[0,1,2]],f[:,[2,3,0]]])
 n=tm.Trimesh(vertices=p,faces=t,process=False).vertex_normals
 uv=p[:,[0,2]]+p[:,1:2]*.31
 print(name,len(p),len(t),p.min(axis=0).round(2),p.max(axis=0).round(2))
 with open('assets/geo/'+name+'.bin','wb') as b:
  b.write(struct.pack('II',len(p),len(t)*3))
  b.write(np.column_stack([p,uv[:,0],n,uv[:,1]]).astype('f4').tobytes())
  b.write(np.array(t,dtype='u4').tobytes())
if __name__=='__main__':
 for name in ['cup','fall']:
  p,q=hand(name)
  for i in range(3):
   p,q=subdivide(p,q)
   export(p,q,name+str(i))
