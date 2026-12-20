"""百夜行. Procession, coin, mask and a book of names. The last 3.3 seconds belong to the paper."""
from pageant import *

def street(x):
    x.mark(0.,'肃静，回避')
    x.drum(0.,-15.13,'giant',tun=1.01)
    luo(x,0.,-23.93,False,p=.14,speed=.81)
    x.gong(0.,-26.4,'ff',.714,.41,d=3.13)
    x.crash(.0,-25.51,'ff_tight',1.13,d=1.32)
    x.brass(0.,'D2 A2 D3',1.31,-24.3,accent=True,v=.86,expr=[1.,.79,.36])
    x.brass(2.,'D2 A2 Eb3',1.37,-25.61,accent=True,v=.91)
    x.choir(-.04,'D2 A2 D3',.92,-26.01,syll='ao',v=.96,n=6,consonant=.37)
    x.choir(1.97,'D2 A2 Eb3',.82,-27.29,syll='ao',v=.92,n=6,consonant=.31)
    x.drums(0.,[(.64,-5.1,'throat'),(1.,-3.7,'skin'),(1.5,-4.2,'slap'),(2.,.8,'earth'),(3.,-5.31,'rim'),(4.,-2.7,'throat'),(5.,-.7,'war'),(5.5,-5.1,'skin'),(6.,-1.2,'war'),(6.5,-3.4,'throat'),(7.,.3,'earth'),(7.5,-3.74,'slap')],-18.63)
    ban(x,1.48,-26.07,p=-.41,speed=.731)
    luo(x,2.,-27.4,True,speed=.86)
    ban(x,3.5,-24.03,p=.21)
    luo(x,5.,-26.38,False,speed=1.09,muted=True)
    luo(x,6.,-28.25,p=-.44,speed=.91,muted=True)
    luo(x,7.,-27.39,speed=.77)
    # One reed answers the pace of two bearers. The unmeasured turn on F5 is an ornamental grace note.
    tune=[('A4',.66,-1.34,-176),('D5',1.16,0,-139),('F5',.18,-2.41),('G5',.46,-1.53,47),('F5',.46,-1.16),('D5',1.08,-1.3,57,-76),
          ('A4',1.,-1.41,-116),('C5',.62,-.78,-67),('D5',.38,-1.51,-51),('G5',1.76,0,-183,-63),('F5',.26,-1.47),('D5',.73,-.44,41),('C5',.32,-2.3),('A4',.93,-.81),('G4',1.,-1.69),(None,.47),('G4',.48,-1.49,-76),('A4',.56,-.46,-66),('C5',.51,-.42,-84),('D5',1.29,.1,-154,-52),('C5',.23,-1.54),('A4',.7,-.74),('G4',.51,-1.12),('D4',1.06,-1.27,0,-101)]
    reed(x,3.99,tune,-24.57,pan=-.23,push=.84,hall=.41,void=.129)
    # The gong does not coincide with every downbeat. Loud and soft sides exchange places.
    for b,small,p,s in [(8.,False,.31,.82),(10.,True,-.34,.83),(12.,False,.17,1.11),(14.,True,.38,.87),(15.,True,-.41,1.),(16.,False,.31,.82),(19.,True,-.24,.88),(22.,False,.36,1.07),(23.,True,-.24,.91)]:
        luo(x,b,-24.2 if not small else -28.31,small,p,s,muted=b in (12,19,22))
    for j,b in enumerate((8.68,9.02,10.68,11.05,13.,14.5,15.5,17.,18.5,20.51,21.5,23.5)):
        ban(x,b,-27.62-(j%3),p=.4*(-1)**j,speed=.76+.16*(j%2))
    x.drums(8.,[(0,1.91,'earth'),(.5,-3.71,'skin'),(1.5,-3.2,'skin'),(2.,.68),(3.,-2.2,'throat'),(4.,1.62,'earth'),(5.,-4.4,'slap'),(5.5,-3.82,'hand'),(6.,.2),(7.,-.64,'throat'),(7.5,-2.97,'skin'),(8.,1.67,'earth'),(9.5,-4.02,'slap'),(11.,.64,'war'),(12.,-1.27,'throat'),(13.51,-2.69,'skin'),(14.,1.,'earth'),(15.,-.93),(15.5,-2.68,'slap')],-19.06,'war')
    for j,(b,p,low) in enumerate([(0,'D1','D2 A2 D3 G3'),(4,'D1','D2 A2 C3 D3'),(8,'G1','G2 D3 F3 G3'),(12,'C2','C2 G2 C3 G3'),(16,'D1','D2 A2 D3 F3'),(20,'Eb1','Eb2 Bb2 Eb3 G3')]):
        x.sub(b,p,3.89,-24.+(1.52 if j in (0,2,4) else 0.),atk=.049,rel=.17)
        for k in range(8):
            q=midi(low.split()[(0,1,2,3,0,2,1,3)[k]])
            x.note(b+k*.5,'vc.',q,.358,-25.03-(k%3)*1.41,pan=.34,v=.76,hall=.27,rel=.076)
            if j>0:x.note(b+k*.5,'pi',q+12,.72,-28.52-1.14*(k%3),pan=-.42,v=.62,lp=8070)
            if k in ([0,4,6] if j%2 else [0,3,6]):
                x.note(b+k*.5,'cb.',midi(p) if midi(p)>29 else midi(p)+12,.493,-24.61,pan=.06,hall=.29)
            if j>=2 and k in (0,4):
                x.note(b+k*.5,'tb.',q+12,.57,-26.12,v=.72,pan=.24)
                x.note(b+k*.5,'hn.',q+12,.62,-27.04,v=.81,pan=-.23)
    x.strings(15.96,'D3 A3 D4 F4',3.91,-29.93,v=.74,atk=.23,trem=True)
    x.strings(19.96,'Eb3 Bb3 D4 G4',3.89,-28.87,v=.83,atk=.21,trem=True,expr=[.46,.71,1.,1.13])
    x.swell(23.98,5.67,-27.2,'cym',release=1.34)
    x.rattle(22.46,1.41,-28.89,-21.9,.186,'skin',pan=.49,tun=1.14)
def rooftops(x):
    x.mark(24.,'深井重楼')
    x.drum(24.,-16.1,'giant')
    x.crash(24.,-26.11,'fff_loose_2',.801,d=4.04)
    for j,(b,du,root,low,high) in enumerate([
        (24,4,'D1','D2 A2 D3 A3','D3 A3 D4 F4'),
        (28,2,'C2','C2 G2 C3 G3','C3 G3 C4 E4'),
        (30,3,'Bb1','Bb1 F2 Bb2 F3','Bb2 F3 A3 D4'),
        (33,3,'A1','A1 E2 A2 E3','A2 E3 G3 C4'),
        (36,4,'G1','G2 D3 G3 Bb3','G3 A3 Bb3 D4'),
        (40,4,'A1','A1 E2 A2 E3','A3 C4 D4 E4')]):
        x.sub(b,root,du-.04,-23.36,atk=.071,rel=.16)
        x.strings(b-.06,high,du+.18,-27.66,v=.84,atk=.152,hall=.37)
        x.brass(b,low,du-.14,-26.12-.47*(j%3),accent=j in (0,2,4),v=.83)
        for k in range(du*2):
            i=[0,1,2,3,1,0,1,2][k]
            p=midi(low.split()[i])
            x.note(b+.5*k,'vc.',p+12,.377,-24.73-k%3*.91,rel=.077,v=.83,pan=.34)
            x.note(b+.5*k+.25,'va.',p+19 if i==0 else p+12,.27,-27.36-k%2*.81,rel=.069,pan=-.13)
    x.horns(24.,[('D4',1.37),('F4',.64,-1.2),('A4',1.88,-.61),('G4',1.08,-1.06),('E4',.72,-1.39),('F4',1.76),('D4',1.51,-.38),('C4',1.12),('A3',1.74,-1.11)],-23.79,v=.92)
    x.line(29.93,'vn',[('F5',1.72),('D5',1.19),('C5',1.32,-1.07),('E5',.71,-1.42),('A4',1.04),('G4',1.21),('D5',1.72),('F5',1.15),('D5',.94),('E5',2.13),('C5',.87),('A4',.77)],-25.6,leg=True,v=.75)
    x.choir(24.,'D3 A3 D4 F4',3.7,-29.61,v=.87,syll='oa',n=7)
    x.choir(36.,'G2 D3 Bb3 D4 A4',3.81,-29.67,v=.79,syll='ao',n=7)
    x.choir(40.,'A2 E3 G3 D4 E4',3.78,-29.67,v=.79,syll='oa',n=7)
    x.drums(24.,[(1,-3.68,'skin'),(1.49,-4.67,'skin'),(2.,-.78,'throat'),(3.5,-2.39,'slap'),(4.,1.59,'earth'),(5.52,-3.98,'throat'),(6.,.93),(7.42,-2.42,'lo'),(8.,-.83,'slap'),(9.,.78),(10.,-.74,'throat'),(11.,-3.37,'skin'),(11.49,-4.3,'slap'),(12.,1.93,'giant'),(13.5,-1.63,'throat'),(15.,-.64,'lo'),(16.,1.18,'earth'),(17.,-2.82,'slap'),(18.,-.76,'skin'),(19.,0,'war'),(19.5,-1.19,'skin')],-19.43,'war')
    luo(x,28.,-26.01,False,speed=.91)
    luo(x,30.,-28.36,True,p=-.31,speed=.82)
    luo(x,34.,-28.01,True,p=.39,speed=.77)
    x.roll(35.37,'zheng','G3 A3 C4 D4 G4 A4 C5 D5 G5 A5',.694,1.37,-25.71,v=.61,pan=-.41)
    x.swell(43.96,4.89,-27.47,'cym',release=.41)
    # A coin hangs in the air between two volleys.
    x.mark(44.,'纸钱')
    x.note(44.,'wind','A5',3.81,-26.92,pan=.22,void=.36)
    x.note(44.09,'pf','A3',3.42,-25.31,lp=4920,pan=-.14,void=.21)
    x.note(46.,'bowl','Eb5',3.04,-30.32,pan=-.24,hall=.67,void=.31)
    x.note(46.22,'cb~','Eb2',3.92,-25.96,v=.73,expr=[.21,.67,.89,1.18])
    x.sub(46.,'Eb1',3.78,-26.2,shape=[.27,.61,1.,.8])
    x.roll(47.921,'pi','Eb3 G3 Bb3 D4 Eb4 G4',.38,1.02,-25.37,v=.74,pan=-.36)
    x.gong(49.96,-27.2,'f',.68,.09,d=1.73,rev=True)
    # Steel rails in a city of wood.
    x.mark(50.,'地府列车')
    x.drum(50.,-16.46,'earth')
    x.strings(49.91,'D2 A2 Eb3 D4 A4',6.12,-27.71,v=.88,trem=True,atk=.114,rel=.141,expr=[.81,.91,.81,1.,.61])
    x.brass(50.,'D2 A2 D3 Eb3',2.02,-24.73,accent=True,v=.97)
    x.brass(52.,'Eb2 Bb2 Eb3 A3',1.22,-25.06,accent=True,v=.87)
    x.brass(54.,'D2 A2 D3 F3',1.56,-24.68,accent=True,v=.88)
    x.sub(50.,'D1',5.71,-23.,atk=.043)
    x.drums(50.,[(1.5,-1.41,'slap'),(2.,1.36,'war'),(3,-3.33,'skin'),(3.5,-3.4,'throat'),(4.,2.33,'earth'),(5.,.11,'war'),(5.5,-1.2,'throat')],-19.91)
    x.rattle(54.,1.817,-28.48,-22.32,.164,'slap',tun=1.037)
    # An eye opens. A melody is interrupted before the last note.
    x.mark(56.,'判官回眸')
    x.note(56.02,'qin','D3',3.7,-26.24,pan=.093,bend=[(.0,.0),(.19,0),(.43,71),(.73,103),(1.23,93)],hall=.61,void=.44)
    x.note(57.06,'vn~','Eb5',2.91,-32.29,v=.72,atk=.27,expr=[.23,.72,1.21])
    ban(x,58.33,-28.7,p=.03,speed=.61)
    x.note(58.36,'wind','Eb6',2.17,-33.04,pan=.31,void=.4)
    x.sub(58.03,'Eb1',1.83,-25.36,atk=.24,shape=[.21,.81,1.])
def archive(x):
    x.mark(60.,'天子殿')
    x.drum(60.,-15.38,'giant',tun=.87)
    x.gong(60.,-25.77,'fff',.67,d=5.1,pan=-.27)
    x.crash(60.,-27.12,'ff_loose',.89)
    x.choir(60.,'D2 A2 D3 F3 A3 D4',4.04,-27.01,n=7,v=.93,syll='aa',expr=[1.,.87,.94,.73])
    x.choir(64.,'Eb2 Bb2 G3 Bb3 Eb4',4.1,-27.78,n=7,v=.89,syll='ao')
    x.brass(60.,'D2 A2 D3 F3 A3',3.86,-24.8,v=.94,accent=True)
    x.brass(64.,'Eb2 Bb2 G3',1.77,-25.19,v=.91,accent=True)
    x.brass(66.,'A2 E3 Bb3',1.53,-25.01,v=.86,accent=True)
    x.strings(59.9,'D2 A2 D3 A3 D4 F4 A4',4.19,-27.3,v=.86,atk=.23)
    x.strings(63.89,'Eb2 Bb2 Eb3 G3 D4 G4',4.19,-27.4,v=.86,atk=.19)
    x.sub(60.,'D1',3.91,-21.78,atk=.021)
    x.sub(64.,'Eb1',2.08,-22.08,atk=.033)
    x.sub(66.,'A1',1.91,-23.48,atk=.081)
    x.drums(60.,[(2.,-3.73,'throat'),(3.51,-4.61,'slap'),(4.,.8,'earth'),(6.,-.9,'war'),(7.5,-3.17,'skin')],-19.13)
    x.mark(68.,'一卷生死')
    # The six beats of the register are written as short strokes without an orchestral bed.
    for j,p in enumerate('D4 A3 D4 Eb4 D4 A3 G3 A3 C4 D4 Eb4 G4'.split()):
        x.note(68.+.5*j,'pi',p,.611,-24.01-j%3*1.2,pan=-.31+j*.043,v=.81,lp=8190,hall=.28)
        if j%2==0:x.note(68.+.5*j,'vcp',midi(p)-12,.61,-24.77-j%3*.62,pan=.36,hall=.35)
        if j>=4:x.note(68.+.5*j+.253,'pi',midi(p)+12,.417,-27.17+j*.03,pan=.36-j*.035,v=.77,hall=.39)
    x.timp(70.11,'D3',-25.13,roll=True,dur=1.58,shape=[.19,.37,.86,1.34])
    x.swell(74.18,3.04,-26.31,'cym',release=2.14)
    x.mark(74.,'纸起如潮')
    x.drum(74.,-16.48,'giant')
    x.gong(74.,-26.1,'ff',1.,.17,d=3.78)
    x.roll(74.05,'zheng','D3 E3 F3 G3 A3 C4 D4 E4 F4 G4 A4 C5 D5 G5 A5 C6',.816,1.79,-24.87,pan=.34,v=.71)
    x.strings(73.97,'D2 A2 D3 F3 A3 D4 A4',3.19,-26.9,v=.82,atk=.114)
    x.strings(76.91,'Bb1 F2 D3 A3 D4 F4',3.18,-26.52,v=.83,atk=.112)
    x.strings(79.93,'C2 G2 E3 G3 C4 E4 G4',4.09,-26.48,v=.88,atk=.1)
    x.strings(83.89,'A1 E2 A2 G3 Bb3 E4 A4',3.7,-26.03,v=.91,atk=.1,rel=.141,trem=True)
    x.choir(74.,'D3 F3 A3 D4',3.17,-29.61,syll='oa',v=.91)
    x.choir(77.,'Bb2 F3 A3 D4 F4',3.09,-29.77,syll='aa',v=.93)
    x.choir(80.,'C3 G3 D4 E4 G4',4.03,-29.44,syll='oa',v=.88)
    x.choir(84.,'A2 E3 G3 Bb3 E4',3.32,-29.13,syll='aa',v=.9,expr=[1.,.93,1.26,1.36])
    x.horns(74.,[('D4',1.38),('F4',1.61),('A4',1.42),('F4',.51,-.89),('D4',1.),('G4',2.07),('E4',1.04),('D4',.89,-.91),('C4',1.01,-.46),('Bb3',.92),('A3',1.51)],-23.97,v=.91,crown=-8.7)
    for j,(b,k,l) in enumerate([(74.,'D1',3.),(77.,'Bb1',3.),(80.,'C2',4.),(84.,'A1',3.49)]):
        x.sub(b,k,l,-22.76,atk=.031,rel=.14)
        x.note(b,'tb.',midi(k)+12,.87,-22.92,v=.93,hall=.41)
    x.drums(74.,[(2.,-1.1,'war'),(3.,.6,'earth'),(4.,-2.46,'throat'),(5.,-1.54,'slap'),(5.5,-3.3,'skin'),(6.,.67,'earth'),(8.,-.31,'war'),(9.,-2.66,'skin'),(9.5,-3.6,'skin'),(10.,.89,'earth'),(11.,-1.37,'war'),(12.,-1.53,'throat'),(13.,-.24,'war')],-18.24)
    x.rattle(84.,3.42,-29.43,-20.7,.247,'skin',tun=.82)
    x.roll(85.89,'hp','C3 E3 A3 Bb3 C4 D4 E4 G4 A4 Bb4 C5 D5 E5 G5 A5 C6 D6',1.64,1.14,-24.76,hall=.36)
    x.swell(87.52,5.96,-25.26,'gong',release=.161)
    x.drum(87.72,-20.26,'floor',tun=.61,hall=.16)
    x.mark(88.,'寂静')
def play(x):
    street(x);rooftops(x);archive(x)
