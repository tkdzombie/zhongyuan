"""Print the film book and projection reference sheet. Uses ReportLab, Pillow and NumPy."""
from pathlib import Path
import csv,json,re,os,sys,math,wave,argparse
import numpy as np
from PIL import Image
from reportlab import rl_config
rl_config.useA85=0
from reportlab.pdfbase import pdfmetrics as fm
from reportlab.pdfbase.ttfonts import TTFont
from reportlab.pdfgen import canvas
from reportlab.lib.colors import HexColor
from reportlab.lib.pagesizes import A4
from source import R,ART,D,TMP
os.chdir(R)
DEST=R/'output/pdf'
DEST.mkdir(parents=True,exist_ok=True)
W,H=864.,486.
BOOK=DEST/'一灯归-电影画册.pdf'
SHEET=DEST/'一灯归-影院试映单.pdf'
for label,filename,num in [('Song','Supplemental/Songti',6),('SongLight','Supplemental/Songti',3),('Strong','Supplemental/Songti',1),('Heiti','STHeiti Light',1),('Roman','Supplemental/Baskerville',0),('Italic','Supplemental/Baskerville',2),('Display','Supplemental/Didot',0)]:
    fm.registerFont(TTFont(label,'/System/Library/Fonts/'+filename+'.ttc',subfontIndex=num))
INK='#07141D';MID='#12202A';PAPER='#F3EADB';PEARL='#FFF2DC';TAN='#E4B679';BRICK='#9D3E23';SABLE='#2F2019';GREY='#94A4AD';SLATE='#40545D';BRASS='#87603D';BLOOD='#60221B'
catalog={int(row['序号']):row for row in csv.DictReader((R/'doc/剧照索引.csv').open(encoding='utf-8-sig'))}
ref=dict(re.findall(r'\[([^\]]+)\]\((https?://[^)]+)\)',(R/'doc/创作手记.md').read_text()))
def url(contains):
    k=next(k for k in ref if contains in k)
    import urllib.parse as up
    return up.quote(ref[k],safe='/%#?&=:+')
def start(target,name,w,h):
    global c,W,H,number
    number=0;W,H=w,h
    c=canvas.Canvas(str(target),pagesize=(w,h),pageCompression=1,lang='zh-CN',pdfVersion=(1,5))
    c.setTitle(name);c.setSubject('七月半，回家吃饭。');c.setCreator('一灯归');c.setAuthor('中元 · 一灯归')
    c.setKeywords('中元节, 一灯归, 三维动画, 放映')
def col(v):return HexColor(v)
def block(x,y,w,h,color):
    c.setFillColor(col(color));c.rect(x,H-y-h,w,h,fill=1,stroke=0)
def line(x,y,u,v,color,width=.5):
    c.setStrokeColor(col(color));c.setLineWidth(width);c.line(x,H-y,u,H-v)
def dot(x,y,r,color):
    c.setFillColor(col(color));c.circle(x,H-y,r,fill=1,stroke=0)
def width(text,font,size,kern):return fm.stringWidth(text,font,size)+max(len(text)-1,0)*kern
def write(x,y,text,font='Song',size=14,color=INK,k=0,anchor='l',limit=None,href=None):
    text=str(text)
    missing=[a for a in text if a!=' ' and ord(a) not in fm.getFont(font).face.charWidths]
    assert not missing,(text,missing,font)
    w=width(text,font,size,k)
    if limit is not None and w>limit:
        size*= (limit-max(len(text)-1,0)*k)/(w-max(len(text)-1,0)*k)
        w=width(text,font,size,k)
    x=x if anchor=='l' else x-w if anchor=='r' else x-w*.5
    assert x>-.1 and x+w<=W+.1 and size>6.7,(number,x,y,text,w,font,size)
    c.saveState()
    t=c.beginText(x,H-y);t.setTextOrigin(x,H-y);t.setFillColor(col(color));t.setFont(font,size)
    if k:t.setCharSpace(k)
    t.textOut(text);c.drawText(t);c.restoreState()
    if href:c.linkURL(href,(x,H-y-size*.27,x+w,H-y+size*.88),relative=0,thickness=0)
    return w
def words(x,y,strings,font='Song',size=14,color=INK,space=24,k=0,limit=None):
    for j,t in enumerate(strings):write(x,y+j*space,t,font,size,color,k,limit=limit)
def clip(x,y,w,h):
    path=c.beginPath();path.rect(x,H-y-h,w,h);c.clipPath(path,stroke=0,fill=0)
def plate(key,x,y,w,h,fx=.5,fy=.5):
    path=ART/(str(key)+'.jpg')
    with Image.open(path) as im:iw,ih=im.size
    zoom=max(w/iw,h/ih)
    dw=iw*zoom;dh=ih*zoom
    c.saveState();clip(x,y,w,h)
    c.drawImage(str(path),x+(w-dw)*fx,H-y-dh-(h-dh)*fy,dw,dh,mask=None)
    c.restoreState()
def page(bg,name):
    global number
    if number:c.showPage()
    number+=1
    c.bookmarkPage('p'+str(number));c.addOutlineEntry(name,'p'+str(number))
    block(0,0,W,H,bg)
def small(x,y,s,fg=BRASS,align='l',size=10.5):
    write(x,y,s,'Heiti',size,fg,1.35,anchor=align)
def mark(x,y,no,color=BRICK):
    block(x,y,18,28,color)
    write(x+9,y+12,'中','Strong',9.3,PEARL,anchor='c')
    write(x+9,y+23,'元','Strong',9.3,PEARL,anchor='c')
    write(x+31,y+19,no,'Song',13.5,BRICK if color==BRICK else PEARL,1.65)
def code(x,y,n,fg=TAN,anchor='l'):
    q=catalog[n];write(x,y,q['镜号']+'    /    '+q['时码 24 fps'],'Roman',10.7,fg,.83,anchor)
def folio(color=BRASS,right=True):
    side=W-36 if right else 36
    write(side,H-23,'%02d'%number,'Italic',11.2,color,.8,'r' if right else 'l')
def headline(x,y,title,fg=INK,size=35,k=3):
    write(x,y,title,'Strong',size,fg,k)
def horizon(n,title,desc,bg=INK,bright=False,extension=''):
    page(bg,title)
    c1,c2,c3=(INK,SLATE,BRASS)if bright else (PEARL,'#DBD1BF',TAN)
    small(42,36,'一 灯 归   /   剧 照',c3)
    code(W-42,36,n,c3,'r')
    plate(n,0,55,W,361.8)
    headline(42,459,title,c1,22,1.9)
    write(234,458,desc,'Song',14,c2,.7,limit=552)
    folio(c3)
def wave_data():
    path=D/'原声/一灯归-电影混音-立体声.wav'
    with wave.open(str(path)) as a:
        n=86;assert a.getsampwidth()==3 and a.getframerate()==48000 and a.getnchannels()==2
        a.setpos(3396*2000);data=a.readframes(n*2000)
        v=np.frombuffer(data,'u1').reshape(-1,2,3).astype('i4')
        x=((v[:,:,0]+(v[:,:,1]<<8)+(v[:,:,2]<<16))<<8).astype('f8')/(2**31)
    trace=np.max(np.abs(x.reshape(860,-1)),axis=1)
    return trace/max(trace)
def book():
    start(BOOK,'中元 · 一灯归  |  电影画册',864,486)
    page(INK,'一灯归')
    plate('cover',0,0,W,H)
    small(45,44,'电 影 画 册',PEARL,size=10)
    write(W-45,44,'A LANTERN HOME','Roman',10.3,PEARL,2.35,'r')
    # 02. A page from a letter. Enough empty space for the missing guest.
    page(PAPER,'一碗新米')
    plate(1,353,0,511,H,.33)
    mark(44,40,'秋尝')
    words(44,165,['婆婆，','今年的新米','給妳盛好了。'],'Song',24.5,SABLE,42,2.3)
    write(44,345,'回家吃飯。','Strong',32,BRICK,3.2)
    line(44,398,302,398,'#CEB99A',.55)
    small(44,428,'农历七月十五',BRASS)
    code(302,428,1,BRASS,'r')
    folio(BRASS,False)
    # 03. The carriage and the lantern travel in opposite directions.
    page(INK,'两条过江的路')
    plate(2,0,0,864,259,.5,.48)
    plate(3,424,272,440,214)
    small(43,302,'山城   /   灯河',TAN)
    headline(43,363,'两条过江的路',PEARL,30,2.7)
    words(44,404,['一列车从桥上过。','桥下，一盏灯载着一只纸鹤。'],'SongLight',15,'#E4DCCA',25,.7)
    code(363,461,3,TAN,'r')
    folio(GREY,False)
    # 04. A detail rhymes with an entire city.
    page('#100F12','一滴水里的楼')
    plate(4,0,0,453,486,.505)
    small(492,51,'灯河   /   一滴水',TAN)
    code(825,51,4,TAN,'r')
    headline(491,123,'江里多了一座城',PEARL,28,2.8)
    words(492,166,['第一座楼，藏在莲瓣的水珠里。','等纸鹤飞到桥下，整片飞檐都亮了。'],'Song',14,'#E3D6BD',24,.4)
    plate(5,492,232,333,177)
    code(492,438,5,TAN)
    folio(TAN)
    # 05. Iron and bronze.
    page(BLOOD,'开关')
    plate(6,0,0,468,486,.50)
    plate(7,468,0,396,218,.45)
    mark(506,257,'开关','#B15734')
    headline(505,340,'门上有一双眼',PEARL,29,2)
    words(506,379,['衔环兽睁眼，锁链绷直。','八声雷鼓落下，纸鹤从门缝穿过。'],'Song',14,'#F8D8B8',25,.55)
    code(506,453,7,TAN)
    folio(TAN)
    horizon(8,'酆都','城门背后，灯火一直铺到山上。河面黑得只剩下光。')
    # 07. Three successive glances.
    page(INK,'百夜行')
    plate(9,0,0,419,202,.4)
    plate(10,0,210,419,194,.5)
    plate(11,427,0,437,404,.51,.44)
    headline(39,454,'百夜行',PEARL,24,3)
    write(194,452,'引魂灯过桥，幡影穿巷。队伍里，有人回了一次头。','Song',14.5,PEARL,.45)
    code(799,452,11,TAN,'r')
    folio(TAN)
    # 08. Silence at the tower.
    page(PAPER,'望乡')
    small(40,46,'望乡台',BRICK)
    write(824,46,'04:00   /   04:40','Roman',11,BRASS,1.1,'r')
    plate(12,40,78,370,233,.49)
    plate(13,421,78,403,233,.44)
    code(40,337,12,BRASS);code(421,337,13,BRASS)
    line(40,361,824,361,'#C6B598',.55)
    headline(39,424,'她认得这一点红。',SABLE,27,1.8)
    words(421,403,['纸鹤落到一双手上。','镜头绕过银灰色的发髻，慢了下来。'],'Song',15,SABLE,26,.25)
    folio(BRASS)
    # 09. Harvest and the first glint of the crown.
    page('#F1E3CA','从一粒米到大地')
    plate(14,0,0,864,262,.5,.49)
    plate(15,0,272,372,214,.48)
    small(408,307,'后土   /   秋尝',BRASS)
    headline(407,365,'从一粒米到大地',SABLE,27.7,2.5)
    words(408,403,['碗里的米粒浮了起来。裂土见光，稻浪涌来。','谷穗低下头，双凤在金冠上抬起头。'],'Song',14.6,SABLE,25,.5)
    code(775,462,15,BRASS,'r');folio(BRASS)
    horizon(16,'后土','她俯下身，摊开手。第一只纸鹤从袖间飞了出来。',PAPER,True)
    # 11. The horizon line is also a cut.
    page('#06111B','倒悬')
    small(40,38,'鹤归   /   两岸',TAN)
    code(824,38,18,TAN,'r')
    plate(18,0,58,864,362)
    headline(39,462,'倒悬',PEARL,23,4)
    write(206,461,'楼顶上方，另一座城的飞檐垂下来。江桥还在原处。','Song',14.5,PEARL,.52)
    folio(TAN)
    # 12. Paper, silk, fire.
    page(INK,'灯起成龙')
    plate(19,0,0,487,486,.53,.48)
    small(522,53,'两界潮   /   点睛',TAN)
    headline(521,131,'灯起成龙',PEARL,32,3)
    words(522,173,['灯盏一盏接一盏离开江面。','绸面成为鳞片，灯芯成了它的眼睛。'],'Song',14,'#ECD8BA',23,.1)
    plate(20,522,237,305,165,.5)
    code(522,432,20,TAN)
    folio(TAN)
    horizon(21,'后土临江','金冠穿出云层。她垂下的珠帘，横过整条江。')
    # 14. In place of an answer.
    page(PAPER,'重逢')
    plate(22,0,0,864,300,.5,.53)
    plate(23,484,307,380,179,.44)
    code(40,341,22,BRASS)
    headline(40,395,'第二只鹤',SABLE,27,2)
    words(41,430,['天亮的时候，桌前还是那把空椅。','碗边多了一只点过朱砂的纸鹤。'],'Song',13.8,SABLE,23,.35)
    # 15. The supplementary take in a full bleed spread.
    page(INK,'两界同天')
    plate('horizon',0,0,W,H)
    # 16. Render comparison. Three materials with one shared projection.
    page(MID,'幕后 · 拍一条灯龙')
    small(41,42,'制作笔记   /   一',TAN)
    write(823,42,'J13    /    06:31:22','Roman',11,TAN,1,'r')
    labels=['三角线框','统一材质','成片光影']
    for j,a in enumerate(('wire','clay','color')):
        plate(a,40+262.3333*j,66,259.44,294,.53,.52)
        small(42+262.3333*j,381,labels[j],TAN, size=10)
    headline(40,446,'拍一条灯龙',PEARL,25,2.2)
    words(253,430,['龙头先转身，后面的鳞片沿弯曲的路径依次跟上。','三幅画取自同一帧，看龙须、牙齿和鼻翼的轮廓。'],'Song',13.1,'#E8DEC9',22,.55)
    folio(TAN)
    # 17. Music cue timing is drawn from the actual printmaster, not an arbitrary graphic.
    page(PAPER,'幕后 · 八声雷鼓')
    small(40,45,'制作笔记   /   二',BRASS)
    write(824,45,'144  BPM      /      D08','Roman',11,BRASS,.85,'r')
    headline(39,117,'八声雷鼓',SABLE,31,2.3)
    words(411,93,['第一声与第二声相隔二十帧，','最后两声只隔五帧。门缝里的风接住了余响。'],'Song',13.5,SABLE,24,.25)
    line(40,152,824,152,'#CAB798',.6)
    env=wave_data();base=273
    for i,v in enumerate(env):
        x=43+778*(i+.5)/len(env)
        a=v*54
        line(x,base-a,x,base+a,'#957750',.64)
    points=[row for row in csv.DictReader((R/'doc/声画同步表.csv').open(encoding='utf-8-sig')) if row['镜号']=='D08' and row['动作或提示'].startswith('雷鼓 ')]
    assert len(points)==8
    for j,q in enumerate(points):
        x=43+778*(int(q['最近帧'])-3396)/86.
        line(x,203,x,339,BRICK,.6);dot(x,203,2.6,BRICK)
        write(x,189,str(j+1),'Display',17,BRICK,anchor='c')
        write(x,358,str(int(q['最近帧'])-3400),'Roman',11,SABLE,anchor='c')
    line(40,384,824,384,'#CAB798',.6)
    small(41,414,'正片混音   /   02:21:16 至 02:24:19',BRASS,size=10)
    write(41,446,'横轴标出距第一声鼓的帧数。到 05:56，同一组鼓以每分钟 120 拍再响一次。','Song',13,SABLE,.4)
    folio(BRASS)
    # 18. Folklore citations are live links.
    page(PAPER,'创作缘起')
    plate(17,563,0,301,486,.48,.5)
    small(40,43,'创作缘起',BRASS)
    headline(40,113,'七月半，回家吃饭',SABLE,29,2.1)
    paras=[
        ('一碗饭','七月半祭祖、荐新的习俗，给了故事第一件道具。','让刚收的米先盛进婆婆的碗里。'),
        ('一盏灯','一些地方在水上放荷花灯。片中的灯多载了一只鹤，','好让家里人认出是哪一户送来的。'),
        ('一座城','鬼门关、奈何桥、望乡台借自丰都传说。倒悬的城、','河灯化龙以及后土临江，是本片的想象。')]
    for i,(h,a,b) in enumerate(paras):
        y=157+76*i
        line(40,y-16,525,y-16,'#CDBBA1',.48)
        write(40,y+10,h,'Strong',15,BRICK,1.2)
        words(130,y+9,[a,b],'Song',13.2,SABLE,22,.17)
    small(41,399,'民俗资料',BRASS,size=9.6)
    for x,label,part in [(40,'中国非物质文化遗产网','三节合一'),(183,'宝鸡青铜器博物院','宝鸡'),(300,'丰都县文化旅游委','丰都县'),(421,'央广网','央广网')]:
        write(x,431,label,'Heiti',10.6,BRICK,.25,href=url(part))
    folio(BRASS,False)
    # 19. Colophon.
    page('#0B1721','影片资料')
    plate('portrait',0,0,273.375,486)
    small(310,44,'影片资料',TAN)
    headline(307,105,'中元 · 一灯归',PEARL,30,3.5)
    write(310,131,'A Lantern Home','Italic',17,TAN,.65)
    info=[('形式','三维动画，无对白，十二章，共 121 镜'),('片长','8 分钟，24 帧每秒，立体声、耳机混音与 5.1 环绕声'),('画幅','3840 × 1608，宽银幕'),('制作','C++ 与 Metal 三维渲染，Mac Studio M3 Ultra')]
    for i,(a,b) in enumerate(info):
        y=178+34*i
        line(310,y-21,822,y-21,'#3F4D53')
        small(310,y,a,TAN);write(382,y,b,'Song',13.5,PEARL,.35)
    line(310,293,822,293,'#3F4D53')
    words(310,317,['乐谱与拟音为本片创作，使用 VSCO 2 及 sfzinstruments 二胡单音。','耳机空间混音采用英国约克大学 SADIE II 的 D1 双耳测量数据。','模型与材质采用自制资产及 Poly Haven、Mint、3DAssets、MakeHuman 素材。','月面来自 NASA / GSFC / Arizona State University，图集由 Ernie Wright 制作。','合照、部分纹样与远景使用图像生成工具。'],'Song',11.4,'#CCCED0',20,.1,limit=511)
    write(310,442,'画册时码依次为分、秒、帧。第十五页为特别镜头《两界同天》的无字海报。','Song',11.1,TAN,.16)
    folio(TAN)
    page(INK,'片名')
    plate(24,0,63,864,361.8)
    assert number==20
    c.save();print(BOOK,BOOK.stat().st_size)
if __name__=='__main__':book()
