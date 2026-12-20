"""Convert a small head region of HM08 into neutral faces and a fitted hair shell."""
from palm import *
quads=np.array(groups['body'])
p0=(P-[0,7.282,.61])*.1
keep=(p0[:,1]>-.141)&(np.abs(p0[:,0])<.08+np.clip(p0[:,1]+.09,0,.04))
f=quads[keep[quads].all(axis=1)]
sel,ids=np.unique(f,return_inverse=True)
v=p0[sel];q=ids.reshape(-1,4)
if __name__=='__main__':
 for a in ['plain','old','young']:
  p=v.copy()
  z=p[:,2];x=p[:,0];y=p[:,1]
  # Small changes in facial proportions. The hard unpainted masks use the neutral fit.
  if a=='old':
   p[:,0]*=1.02+.074*np.exp(-((y+.06)/.052)**2)
   p[:,1]-=.0058*np.exp(-((y+.049)/.041)**2-(abs(x)-.035)**2/.00071)
   p[:,2]-=.0041*np.exp(-((y+.068)/.03)**2)
  if a=='young':
   p[:,0]*=.95+.064*np.exp(-((y+.038)/.028)**2)
   p[:,2]-=.005*np.exp(-(x/.018)**2-((y+.032)/.026)**2)
   p[:,1]=np.where(p[:,1]<-.027,p[:,1]*.943,p[:,1])
  export(p,q,'human-'+a+'0')
  pp,f=subdivide(p,q)
  export(pp,f,'human-'+a+'1')
  pp,f=subdivide(pp,f)
  export(pp,f,'human-'+a+'2')
  t=np.vstack([f[:,[0,1,2]],f[:,[2,3,0]]])
  N=tm.Trimesh(vertices=pp,faces=t,process=False).vertex_normals
  ratio=(pp[:,2]-.017)/np.maximum(.005,np.hypot(pp[:,0],pp[:,2]-.017))
  line=-.022+.089*np.clip(ratio,0,1)**1.16+.012*np.exp(-(pp[:,0]/.042)**2)
  line+=.0016*np.sin(pp[:,0]*237)
  line-=np.maximum(0,-ratio)*.064
  zone=(pp[:,1]>line)&(np.abs(pp[:,0])<.081)
  F=f[zone[f].all(axis=1)]
  idx,g=np.unique(F,return_inverse=True)
  out=pp+N*(.005+np.clip(pp[:,1]+.08,0,.2)*.037)[:,None]
  export(out[idx],g.reshape(-1,4),'hair-'+a)
