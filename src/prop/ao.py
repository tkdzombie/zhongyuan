from package import read,chart,D,R
import numpy as np
import os,subprocess
os.chdir(R)
P=[];I=[]
base=0
for name in chart():
    buf,idx=read(name)
    P.append(buf[:,[0,1,2,4,5,6]])
    if name not in ('Fire','Ember'):
        I.append(idx+base)
    base+=len(buf)
p=np.vstack(P).astype('<f4');i=np.vstack(I).astype('<u4')
with (D/'trace.in').open('wb') as f:
    np.array([len(p),len(i)],'<u4').tofile(f)
    p.tofile(f)
    i.tofile(f)
subprocess.run(['clang++','-std=c++20','-fblocks','-O3','-ffast-math','src/prop/occlusion.cpp','-o','bin/lamp_occlusion'],check=True)
subprocess.run(['bin/lamp_occlusion'],check=True)
a=np.fromfile(D/'shade.bin','u1').reshape(-1,8)
assert a.shape[0]==len(p)
print(a.mean(axis=0))
