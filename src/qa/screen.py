"""Decode a complete reel and measure clipped values, empty frames and temporal jumps within each cut."""
import os,sys,json,subprocess
import numpy as np
import cv2
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from timeline import frames
def stats(video,start,out,w=336):
 path=Path(video)
 raw=cv2.VideoCapture(str(path))
 rate=raw.get(cv2.CAP_PROP_FPS)
 num=int(raw.get(cv2.CAP_PROP_FRAME_COUNT))
 size=(int(raw.get(3)),int(raw.get(4)))
 ratio=size[1]/size[0]
 print(path,rate,num,size)
 row=[];prev=None
 table={};last=0
 for a,b,f,d,h,n in frames():
  table[f]=(chr(65+a)+str(b+1).zfill(2),n,d)
 def done():
  nonlocal row,last
  if not row:return
  r=np.array(row)
  p=r[:,2]
  peak=np.argmax(p)
  low=np.argmin(r[:,1])
  high=np.argmax(r[:,1])
  nl=np.argmin(r[:,5])
  filt=np.maximum(.5,cv2.blur(p.reshape(-1,1),(1,9)).ravel())
  anomaly=p/filt
  m=np.argmax(anomaly)
  ident,n,d=table.get(last,('X','',len(row)))
  noted=(p[peak]>39 and anomaly[peak]>2.2 or (p[m]>5 and anomaly[m]>3.3) or r[:,1].min()<11 or r[:,1].max()>205)
  line='%s %05d %3d | %.0f–%.0f / Δ%.1f(%.1f@%d) / jump %.2fx@%d / white %.2f%% / detail %.1f@%d %s %s'%(ident,last,len(row),r[low,1],r[high,1],np.median(p),p[peak],peak+last,anomaly[m],m+last,r[:,4].max()*100,r[nl,5],nl+last,n,'!!' if noted else '')
  if not os.getenv('BRIEF') or noted: print(line)
  row=[]
 t=0;all_metrics=[]
 while True:
  valid,pic=raw.read()
  if not valid:break
  frame=start+t
  if frame in table or t==0:
   done();last=frame;prev=None
  small=cv2.resize(pic,(w,round(w*ratio)),interpolation=cv2.INTER_AREA)
  gray=cv2.cvtColor(small,cv2.COLOR_BGR2GRAY)
  d=cv2.absdiff(small,prev).mean() if prev is not None else 0
  m=[frame,float(gray.mean()),float(d),float((gray<5).mean()),float((gray>=249).mean()),float(cv2.Laplacian(gray,cv2.CV_16S).std()),*[float(x) for x in small.mean(axis=(0,1))]]
  all_metrics.append(m);row.append(m)
  prev=small;t+=1
 done()
 raw.release()
 assert t==num and num>0 and abs(rate-24)<.001,(t,num)
 a=np.array(all_metrics)
 print('decoded',t,'mean',np.round(a[:,1].mean(),2),'black',sum(a[:,1]<4),'hot',sum(a[:,1]>243))
 np.savetxt(out,a,header="frame luma delta black white edge b g r",fmt='%.5f')
if __name__=='__main__':
 stats(sys.argv[1],int(sys.argv[2])if len(sys.argv)>2 else 0,'log/'+Path(sys.argv[1]).stem+'.metrics')
