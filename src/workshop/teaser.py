"""Theatre trailer paper cut. Row = beat, shot, trim inside original shot."""
from pathlib import Path
import json,sys,csv
ROOT=Path(__file__).resolve().parents[2]
PLAN=json.loads((ROOT/'src/finish/plan.json').read_text())
SHOTS={z['shot']:z for z in PLAN['shots']}
TEMP=ROOT/'cache/workshop'
# All source INs are frame numbers with a relative trim. All OUTs are exclusive.
BOARD=[
 (0,'A01',33),(4,'A04',48),(8,'A02',34),(10,'A05',95),(13,'C01',52),
 (16,'B03',21),(20,'C02',26),(22,'C09',49),
 (24,'D03',31),(26,'D07',24),(27,'D04',31),(28,'D05',10),(29.5,'D08',59),(30,'D09',52),(31,'D11',23),
 (32,'E01',72),(36,'E06',31),(38,'F09',11),(39,'F13',55),
 (40,'G02',64),(44,'G03',66),(46,'G06',119),
 (48,'G07',17),(50,'H03',47),(52,'H05',41),(54,'H06',50),
 (56,'H07',28),(60,'H08',49),(61.5,'I02',23),(63,'I06',55),
 (64,'I07',34),(68,'J01',57),(69,'I11',22),(70,'J06',9),(71,'J08',53),
 (72,'J12',34),(73.5,'J13',40),(76,'J14',27),(78,'J15',47),
 (80,'K03',9),(85.5,'K06',35),(87,'K08',12),
 (88,'L07',26)]
def fr(b):return int(b*15+.5)
def edit():
    ls=[]
    for i,(beat,k,offset) in enumerate(BOARD):
        z=SHOTS[k];length=fr(BOARD[i+1][0] if i+1<len(BOARD) else 96)-fr(beat)
        start=z['start']+offset
        assert offset>=0 and offset+length<=z['length'],(k,offset,length,z['length'])
        ls.append(dict(beat=beat,frame=fr(beat),length=length,src=start,shot=k,title=z['name'],reel=PLAN['reels'][start//960]))
    assert sum(v['length'] for v in ls)==1440
    return ls
def csvfile(ls):
    sys.path.insert(0,str(ROOT/'src'))
    from timeline import fmt
    with (ROOT/'doc/预告剪辑表.csv').open('w',encoding='utf-8-sig',newline='') as fp:
        w=csv.writer(fp);w.writerow(('镜头','名称','预告时码','节拍 96 BPM','正片时码','正片起始帧','帧数'))
        for z in ls:w.writerow([z['shot'],z['title'],fmt(z['frame']),z['beat'],fmt(z['src']),z['src'],z['length']])
def proxy(name):
    path=ROOT/'test'/(name+'.mp4')
    if path.is_file():return path
    return ROOT/'test'/(name[3:].upper()+'.mp4')
def load(ls,reader):
    import cv2,numpy as np
    grouped={}
    for i,v in enumerate(ls):
        src=v['src'];last=src+v['length']
        for n in reader(i,v):
            assert src<=n<last
            grouped.setdefault(v['reel'],{}).setdefault(n%960,[]).append((i,n))
    for name,wanted in grouped.items():
        p=proxy(name)
        v=cv2.VideoCapture(str(p))
        for idx in range(max(wanted)+1):
            if not v.grab():raise RuntimeError((idx,name))
            if idx in wanted:
                ok,im=v.retrieve();assert ok
                for i,n in wanted[idx]:yield i,n,im
        v.release()
def inspect(ls,mode):
    import cv2
    folder=ROOT/'test'/mode
    folder.mkdir(exist_ok=True,parents=True)
    def needs(i,z):
        p=z['src'];l=z['length']
        if mode=='ends':return sorted([p,p+l//2,p+l-1])
        return list(range(p,l+p,7))
    for i,n,bgr in load(ls,needs):
        k=ls[i]['shot']
        cv2.imwrite(str(folder/f'trs{i:02}_{k}_{n:05d}.png'),cv2.resize(bgr,(504,211),interpolation=cv2.INTER_AREA))
def most(ls):
    import cv2
    folder=ROOT/'test'/'possible'
    folder.mkdir(exist_ok=True,parents=True)
    def needs(i,z):
        p=z['src'];l=z['length']
        return [p+int(l*u) for u in [.034,.16,.29,.43,.58,.74,.88,.96]]
    seq=[]
    for i,t in enumerate(PLAN['shots']):
        seq.append({**t,'src':t['start'],'reel':PLAN['reels'][t['start']//960]})
    for i,n,bgr in load(seq,needs):
        k=seq[i]['shot']
        cv2.imwrite(str(folder/f'{k}_{n:05d}.png'),cv2.resize(bgr,(452,189),interpolation=cv2.INTER_AREA))
if __name__=='__main__':
    ls=edit()
    csvfile(ls)
    for mode in sys.argv[1:]:
        if mode=='all':most(ls)
        else:inspect(ls,mode)
    print('checked',len(ls),'clips / 96 beats / 1440 frames')
