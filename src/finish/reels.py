"""Timeline metadata and immutable sequence manifest. Run on the edit machine from project root."""
from pathlib import Path
import csv,sys,json,bisect
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from timeline import BPM, S,frames,fmt,TITLES
REELS=['00_a4','01_b5','02_c3','03_d1','04_e3','05_f4','06_g3','07_h3','08_i5','09_j4','10_k3','11_l3']

def plan():
    meta={'title':'中元 · 一灯归','album':'中元 · 一灯归','genre':'三维动画','comment':'农历七月半。一只纸鹤，替一个想家的人过江。'}
    shots=[]
    for j,k,start,d,fpb,name in frames():
        shots.append(dict(start=start,length=d,shot=chr(65+j)+f'{k+1:02d}',name=name))
    assert len(shots)==121 and sum(x['length'] for x in shots)==11520
    return {'meta':meta,'shots':shots,'reels':REELS,'chapters':TITLES,'bpm':BPM,'fps':24}
def cue_sheet(sequence):
    rows=[]; pos=[x['start'] for x in sequence['shots']]
    for i in range(12):
        c=chr(65+i)
        for part,label in [('score','配乐'),('sound','拟音与环境声')]:
            f=Path(f'cache/score/{part}_{c}.json')
            if not f.exists():continue
            for beat,t,name in json.loads(f.read_text()):
                if not 0<=t<480:continue
                n=int(t*24+.5)
                k=bisect.bisect_right(pos,n)-1
                j=sequence['shots'][k]
                error=(t-n/24)*1000
                rows.append([n,round(t*48000),fmt(n),j['shot'],TITLES[i],j['name'],label,name,BPM[i],beat,round(error,1)])
    with open('doc/声画同步表.csv','w',encoding='utf-8-sig',newline='') as out:
        w=csv.writer(out)
        w.writerow(['最近帧','起始采样 48 kHz','时码 分秒帧','镜号','章名','镜头','声部','动作或提示','BPM','章内拍位','距最近帧 毫秒'])
        w.writerows(sorted(rows))
    print('Cues',len(rows))
if __name__=='__main__':
    s=plan()
    Path('src/finish/plan.json').write_text(json.dumps(s,ensure_ascii=False,indent=1))
    cue_sheet(s)
