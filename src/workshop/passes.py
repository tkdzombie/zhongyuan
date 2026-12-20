"""Render independent animated wire and clay passes. They share the film clock with the hero images."""
from prep import *
import subprocess as sp
from time import time
CARDS=[
 (1932,'C01','莲灯','河灯逐浪起伏。镜头越过折纸的尖角，灯火在水中散开。','LOTUS'),
 (160,'A02','新米','米粒先后落下，各自翻转、轻弹，最后停在碗里。','HARVEST'),
 (1200,'B03','过江','镜头贴着轨道迎向列车，用近处的桁架衬出车速。','CROSSING'),
 (3160,'D04 / D05','叩关','沿门钉弧面掠过的火光，在青铜兽眼里重新亮起。','THRESHOLD'),
 (3884,'E01','酆都','楼阁逐层向山上叠起，灯火沿街巷一直铺到月下。','FENGDU'),
 (5947,'G02','望乡','从她身后靠近。焦点落在盘起的银发上，镜面逐渐虚化。','HOMESICKNESS'),
 (7170,'H05 / H06','冠冕','金、玉和皮肤各有光泽，镜头从凤冠移向紧闭的双眼。','REGALIA'),
 (7342,'H07','后土','镜头绕着合拢的双手向后拉，衣袖和飘带在风里舒展。','HOUTU'),
 (8208,'I07','倒悬','酆都悬在江城上方。桥、灯和楼群共用一道闪电。','INVERSION'),
 (9360,'J13 / J14','灯龙','从龙眼拉开，擦过龙须，切到江上追随游动的灯火。','DRAGON'),
 (9840,'K03','临江','越过江桥，后土、灯龙和万家灯火在一幅画面中相遇。','CONFLUENCE'),
 (11340,'L07','一灯归','每一道笔画都有厚度，金光从字面流到水里。','THE RETURN')]
W,H=1920,804
def workdir():return ROOT/'cache/workshop'
def clip(j,mode):return workdir()/f'{j+1:02d}-{mode}.mov'
def generate(items,modes=(3,4)):
    d=prepare()
    for j in items:
        f,code,*_=CARDS[j]
        for m in modes:
            out=clip(j,m)
            if out.is_file():continue
            tmp=out.with_stem(out.stem+'.partial')
            cmd=['bin/yideng','-w',str(W),'-h',str(H),'-n',str(10 if m==3 else 8),'-mode',str(m),'-iris','0','-dof','0','-shutter','.138','-vol','2','-sm','3072','-tex','768','-f',str(f),'-count','120','-raw','8']
            mux=['bin/ffmpeg','-loglevel','error','-xerror','-y','-f','rawvideo','-pix_fmt','rgba','-s',f'{W}x{H}','-framerate','24','-i','pipe:0','-c:v','libx264rgb','-threads','5','-preset','veryfast','-crf','8','-g','24','-an',str(tmp)]
            start=time()
            with open(out.with_suffix('.log'),'wb') as log:
                a=sp.Popen(cmd,cwd=d,stdout=sp.PIPE,stderr=log)
                b=sp.Popen(mux,cwd=d,stdin=a.stdout,stderr=log)
                a.stdout.close()
                br=b.wait();ar=a.wait()
            if ar or br:raise RuntimeError(out)
            tmp.replace(out)
            print('pass',j+1,code,m,round(time()-start,1),'s',round(out.stat().st_size/1e6,1),'MB',flush=True)
if __name__=='__main__':
    generate([int(x)-1 for x in sys.argv[1:]] if len(sys.argv)>1 else range(12))
