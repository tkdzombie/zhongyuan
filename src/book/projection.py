"""Projectionist's sheet. Final size, CPL title, and colour results must come from the verified release."""
from press import *
import press as design,shutil
def run(preview):
    full=R/'production/dcp'
    if preview:
        doc=json.loads((R/'log/dcp/trial-report.json').read_text())
        doc['files']=[]
        doc['frames']=11520
        target=TMP/'sheet-test.pdf'
    else:
        doc=json.loads((full/'scope-report.json').read_text())
        report=(full/'scope-verification.txt').read_text()
        assert doc['frames']==11520 and doc['size']==[4096,1716]and doc['audio_samples']==23040000
        assert '4096x1714' in report and doc['title'] in report and 'unencrypted' in report
        assert len(doc['files'])==6
        qa=json.loads((full/'scope-color.json').read_text())
        assert qa['frames']==11520 and not qa['suspect']
        target=SHEET
    w,h=A4
    start(target,'中元 · 一灯归   影院试映单',w,h)
    page('#FFFCF5','试映单')
    c=design.c
    edge=36
    width=w-2*edge
    block(0,0,w,86,INK)
    write(edge,29,'影 院 试 映 单','Heiti',10,TAN,1.6)
    write(edge,65,'中元 · 一灯归','Strong',26,PEARL,2.1)
    write(w-edge,32,'A Lantern Home','Italic',15,TAN,.5,'r')
    write(w-edge,62,'08:00     /     24 fps     /     5.1','Roman',12,PEARL,1,'r')
    write(edge,114,doc['title'],'Roman',13,INK,.28,'l',limit=width)
    line(edge,126,w-edge,126,'#BCB49E',.5)
    size=sum(row['bytes'] for row in doc['files'])/1e9
    caption='试排稿，待全片校验' if preview else '六个文件，共 %.2f GB'%size
    for i,(label,body)in enumerate([
        ('封装','SMPTE DCP，单卷，未加密。'+caption+'。'),
        ('画面','Scope 4K，4096 × 1716，JPEG 2000，12 位 XYZ。有效画面高 1714 像素。'),
        ('声音','5.1，48 kHz / 24 位 PCM。声道依次为 L、R、C、LFE、Ls、Rs。全片无对白。')]):
        y=149+i*21
        write(edge,y,label,'Heiti',10.6,BRICK,1)
        write(edge+48,y,body,'Song',11.2,INK,.08,limit=width-49)
    block(edge,213,width,49,'#EFE5D4')
    write(edge+12,233,'请整目录导入，保留文件名和层级。按 Scope 遮幅，保持原比例。','Strong',11.5,SABLE,.14)
    write(edge+12,251,'片中有闪电、亮度骤变和高速旋转。开场前请在本厅完成画面与六声道试放。','Song',10.6,SABLE,.2)
    write(edge,295,'试映位置','Strong',16,INK,1.8)
    write(w-edge,295,'时码从 00:00:00 起，依次为分、秒、帧。','Heiti',9.6,SLATE,.05,'r')
    # The plates are actual decoded XYZ samples, not re-renders.
    checks=[
      (1,349,'00:14:13','暗部与烛光','台灯在左，相框在两支红烛之间。','检查窗帘暗纹能否辨认，烛火有无断层。'),
      (2,1260,'00:52:12','左右声道','山城列车迎面驶来，车头擦过镜头右侧。','确认运动方向与声像相符。'),
      (8,3939,'02:44:03','遮幅与黑位','酆都全景。检查月轮、屋檐和江面灯火。','保留上下边缘，避免过度放大或二次裁切。'),
      (19,9406,'06:31:22','高光与瞬态','灯龙抬头，左侧闪电掠过，鳞片仍能分辨。','留意鼓点与吐息，确认无过载、破音。'),
      (22,10415,'07:13:23','弱音与同步','两只纸鹤的喙相触，听一粒米落碗的轻响。','核对声画同步，保留片尾最后一段余响。')]
    for i,(key,f,t,label,a,b) in enumerate(checks):
        y=309+82*i
        line(edge,y,w-edge,y,'#CABDA7',.45)
        idx=key
        if not preview:
            path=R/'log/dcp'/('scope-'+str(f)+'.jpg')
            idx='qc'+str(f)
            shutil.copyfile(path,ART/(idx+'.jpg'))
        plate(idx,edge,y+10,145,61)
        write(194,y+26,t,'Roman',12.4,BRICK,.85)
        write(286,y+26,label,'Strong',12.5,INK,1.2)
        words(194,y+46,[a,b],'Song',10.8,INK,16,.17)
    line(edge,720,w-edge,720,'#CABDA7',.55)
    write(edge,747,'另听 02:21:16 至 02:24:19 的八声雷鼓，核对低频连续性与厅内共振。','Song',11.3,INK,.13)
    write(edge,768,'软件已核对 11,520 帧和六声道混音。缩图仅供定位，不作放映亮度或色彩的校准依据。','Song',10.4,SLATE,.05)
    line(edge,787,w-edge,787,'#CABDA7',.45)
    write(edge,807,'一 灯 归     /     影 厅 放 映','Heiti',9,BRICK,.45)
    write(w-edge,807,'Scope     2D     4K     5.1     OV','Roman',10.4,SLATE,.6,'r')
    c.save();print(target,target.stat().st_size)
if __name__=='__main__':run('--preview' in sys.argv)
