"""鹤归. Accelerated 120 BPM. The homecoming theme is carried in the middle of the orchestra."""
from stage import *
from music_d import invocation

def rush(x,b,dur,keys,g=-25.,sixteenths=False,fast=False):
    # A succession of contrary bow strokes across the second and third subdivisions.
    keys=keys.split()
    for j in range(round(dur*2)):
        i=[0,1,2,0,3,2,1,3,0,1,2,3,1,2,0,3][j%16]
        k=midi(keys[i])
        p=b+j*.5
        amp=g-(j%3)*1.21
        x.note(p,'vc.',k,.381,amp,v=.81,pan=.31,rel=.084,hall=.27)
        x.note(p,'va.',k+12,.36,amp-2.61,v=.77,pan=-.11,rel=.087,hall=.31)
        if j%3==0:
            x.note(p,'cb.',midi(keys[0])-12,.47,amp-.24,v=.81,pan=.14,hall=.27)
        if sixteenths:
            q=midi(keys[(i+1)%4])
            if fast or j%4 in (0,1,3):x.note(p+.25,'vn.',q+12,.239,amp-3.34,v=.71,pan=-.41,rel=.077)
            x.note(p+.25,'pi',q+12,.53,amp-5.38,v=.77,pan=-.34,lp=8210,hall=.34)
def lift(x):
    x.mark(0.,'沿衣飞行')
    x.drum(0.,-16.24,'earth',tun=.94)
    x.crash(0.,-27.27,'ff_loose',.92,d=3.46)
    for j,(b,d,base,tone,colour,fig) in enumerate([
      (0.,4,'B1','B1 F#2 D3 A3 D4 F#4 B4','B2 F#3 D4 F#4','B2 F#3 A3 D4'),
      (4.,4,'G1','G2 D3 G3 B3 D4 A4','G2 D3 B3 D4','G2 D3 G3 B3'),
      (8.,2,'A1','A1 E2 A2 E3 D4 A4','A2 E3 A3 D4','A2 E3 A3 D4')]):
        x.sub(b,base,d-.08,-23.22,atk=.054,rel=.17)
        x.strings(b-.061,tone,d+.154,-26.87,atk=.171,v=.82,expr=[.91,.99,.79,.89])
        x.brass(b,'B1 F#2 D3' if j==0 else 'G2 D3 B3' if j==1 else 'A2 E3 A3',d*.95,-26.67,v=.86,accent=True)
        x.choir(b,colour,d,-29.14,n=8,syll=['oa','ao','ua'][j],v=.74,expr=[.8,1.,.83,.69])
        rush(x,b,d,fig,-25.13,sixteenths=j>0)
    x.horns(.0,[('D4',1.36),('B3',.68,-.71),('F#4',1.93,.72),('G4',1.03),('F#4',.86,-1.04),('D4',1.17,-.73),('B3',.95,-1.73),('A3',1.84,-1.)],-23.71,v=.84)
    x.line(.16,'vn',[('F#5',1.61),('D5',.67,-1.06),('F#5',1.49),('G5',.83),('B5',1.11),('A5',.67,-.46),('G5',1.34),('F#5',1.49),('E5',.67,-.73)],-26.12,v=.81,leg=True,hall=.43)
    x.drums(0.,[(1.5,-4.2,'skin'),(2.,.31,'war'),(3.,-2.73,'slap'),(3.5,-4.27,'throat'),(4.,1.27,'earth'),(5.5,-3.34,'slap'),(6.,-1.47,'throat'),(7.,-.61,'war'),(8.,1.14,'earth'),(9.,-2.79,'skin'),(9.5,-3.92,'skin')],-19.4)
    x.roll(9.51,'zheng','A3 B3 D4 E4 F#4 A4 B4 D5 E5 F#5 A5 B5',.763,1.68,-26.11,v=.64,pan=-.31)
    # One bird in the air. The phrase is answered in two registers.
    x.mark(10.,'振翅')
    x.strings(9.89,'D2 A2 F#3 A3 D4 E4',4.22,-27.76,v=.68,atk=.24)
    x.strings(13.87,'G2 D3 G3 B3 D4 A4',4.24,-27.07,v=.73,atk=.23,expr=[.64,.83,.91,1.09])
    x.sub(10.,'D1',3.86,-25.63,atk=.19)
    x.sub(14.,'G1',3.94,-25.,atk=.106)
    x.bamboo(10.,[('A4',.83,-.93,dict(slide=-123)),('D5',1.71,0.,dict(leg=True,slide=-114)),('B4',.61,-.51,dict(leg=True)),('A4',.86,-1.14,dict(leg=True)),('G4',1.,-.77,dict(leg=True)),('D4',1.71,-.89),('E4',.51,-.31,dict(leg=True)),('G4',.69,-.31,dict(leg=True))],-23.12,tone='flv',pan=-.13,air=-19.41)
    x.bow(10.,'vc',[(.0,'D3',1.99), (2.,'F#3',1.027,-.91), (3.,'A3',1.071), (4.,'B3',1.716,.4),(5.69,'A3',1.21), (6.91,'G3',1.06,-.81)],-24.33,leg=True,pan=.28,v=.69)
    x.perc(10.011,'BellTree_Stroke3_v1_Sum',-35.12,(-.67,.41),.79,dur=2.68,hall=.67,void=.24)
    x.note(12.,'stone','F#5',2.84,-33.91,pan=.33,hall=.49)
    x.drum(14.,-21.97,'floor',tun=1.12)
    x.roll(15.74,'hp','G3 A3 B3 D4 E4 G4 A4 B4 D5 E5 G5 D6',1.73,1.68,-26.18)
    x.timp(14.12,'D3',-24.63,dur=1.94,roll=True,shape=[.19,.31,.81,1.07])
    x.swell(17.69,4.38,-26.39,'cym',release=1.82)
    x.drum(17.5,-21.37,'skin',pan=-.33)
    # F natural returns over the crowd of wings. A different realm is behind them now.
    x.mark(18.1,'千鹤')
    x.drum(18.1,-16.36,'giant')
    x.crash(18.07,-25.74,'ff_loose',.836,d=3.2)
    x.gong(18.1,-26.64,'ff',.67,.37,d=4.87)
    for j,(b,d,root,vo,choir,frame) in enumerate([
        (18.,3.,'D1','D2 A2 D3 F3 A3 D4 A4','D3 A3 D4 F4 A4','D3 A3 C4 D4'),
        (21.,3.,'C2','C2 G2 E3 G3 C4 E4 G4','C3 G3 D4 E4 G4','C3 G3 C4 E4'),
        (24.,4.,'Bb1','Bb1 F2 D3 A3 D4 F4','Bb2 F3 A3 D4 F4','Bb2 F3 A3 D4'),
        (28.,4.,'A1','A1 E2 A2 G3 D4 E4','A2 E3 G3 D4 E4','A2 E3 A3 D4')]):
        x.sub(b,root,d-.04,-22.47,atk=.061,rel=.21)
        x.strings(b-.113,vo,d+.21,-26.86,v=.83,atk=.191)
        x.choir(b,choir,d+.13,-28.61,n=8,syll=['oa','aa','ao','ou'][j],v=.87)
        rush(x,b,d,frame,-24.77,True,True)
        x.note(b,'tb.',midi(root)+12,.86,-24.22,v=.83,pan=.3)
        x.note(b,'tu',midi(root)+12,d*.87,-24.26,v=.89,pan=.06)
    home=[('A3',.71,-1.06),('D4',1.77,.16),('C4',.57,-.81),('A3',1.29,-.91),('G3',.81,-1.17),('D3',.79,-.98),('F3',1.19),('A3',.84,-.31),('D4',1.31,.28),('C4',.73,-.73),('A3',1.51,-.41),('G3',.54,-1.01),('E3',1.38)]
    x.horns(18.03,home,-23.11,v=.89,crown=-8.77)
    x.line(18.04,'vn',home,-25.13,v=.88,leg=True,trans=12,pan=-.37)
    x.drums(18.,[(1.44,-2.84,'throat'),(2.,.34,'war'),(3.,.73,'earth'),(4.,-2.05,'slap'),(5.,-.8,'throat'),(5.5,-2.94,'skin'),(6.,1.03,'earth'),(7.,-4.06,'slap'),(8.,.42,'war'),(9.01,-3.63,'hand'),(9.51,-3.82,'skin'),(10.,1.77,'giant'),(11.,-2.97,'throat'),(12.51,-2.71,'slap'),(13.41,.03,'war')],-19.17)
    x.swell(27.96,3.81,-29.58,'cym',release=1.71)
    x.mark(28.,'穿过奈何桥')
    x.gong(28.,-28.44,'mf',.823,d=2.731)
def climb(x):
    # A helix: each sixteenth spirals up by one pentatonic step, with overlapping waves.
    x.mark(32.5,'逆流')
    x.strings(31.86,'D2 A2 Eb3 A3 D4 F4',3.64,-27.53,trem=True,atk=.21,v=.87)
    x.strings(35.44,'Eb2 Bb2 G3 D4 A4',2.76,-26.73,trem=True,atk=.19,v=.84)
    x.brass(32.46,'D2 A2 D3 Eb3',1.33,-24.74,accent=True,v=.93)
    x.brass(34.,'G2 D3 G3',1.39,-25.03,accent=True,v=.92)
    x.brass(35.5,'Eb2 Bb2 G3 D4',.746,-25.14,accent=True,v=.92)
    x.brass(36.25,'F2 C3 F3 D4',1.13,-25.21,accent=True,v=.93)
    x.sub(32.41,'D1',3.,-22.18,atk=.04)
    x.sub(35.5,'Eb1',2.49,-23.01,atk=.04)
    seq='D3 F3 G3 A3 C4 D4 F4 G4 A4 C5 D5 F5 G5 A5 C6 D6'.split()
    for j in range(4):
        p=32.04+j*1.48
        for k in range(8):
            n=seq[j*2+k]
            x.note(p+.183*k,'zheng',n,.91,-27.9-.29*k,pan=-.61+.158*k,hall=.42,v=.73)
            if k%2==0:x.note(p+.183*k,'va.',n,.33,-26.87,hall=.31)
    x.drums(32.,[(.5,.61,'war'),(1.32,-3.27,'throat'),(2.,1.07,'earth'),(2.74,-2.26,'skin'),(3.5,.71,'war'),(4.25,1.39,'earth'),(4.63,-3.49,'skin'),(5.,-2.34,'slap'),(5.5,.87,'earth')],-18.56)
    x.drum(38.3,-17.34,'floor')
    x.note(38.,'cb~','A1',5.47,-24.92,atk=.241,v=.83,expr=[.57,.86,1.,1.17])
    x.strings(37.86,'A2 E3 A3 Bb3 D4 E4',5.57,-27.86,v=.87,trem=True,atk=.43,rel=.118,expr=[.21,.72,1.,1.19])
    x.choir(38.,'A3 D4 E4 G4 A4',5.11,-28.74,n=8,syll='ua',v=.83,expr=[.17,.56,.81,1.,1.27])
    x.swell(43.34,6.27,-25.24,'cym',release=.106)
    x.swell(43.33,7.14,-26.61,'gong',pan=.42,release=.161)
    x.timp(38.73,'A2',-22.04,dur=2.33,roll=True,shape=[.18,.37,.69,1.17])
    x.drums(38.,[(1.,-.96),(2.43,-2.3,'throat'),(3.,0,'earth'),(4.5,-2.41,'skin')],-20.,'war')
    x.rattle(41.12,2.09,-28.74,-21.48,.19,'skin',tun=.96)
    x.mark(43.41,'白')
    # Against the inversion, a single quiet call. The first skyline is made present by the answer.
    x.note(44.23,'pf','A4',2.71,-26.46,pan=.11,lp=4980,hall=.71,void=.47)
    x.note(45.12,'pf','D5',3.33,-25.51,pan=.18,lp=5210,hall=.73,void=.51)
    x.gong(45.89,-27.51,'ff',.43,pan=.13,d=5.48,hall=.54,void=.32,lp=4590)
    x.sub(45.925,'D1',4.36,-21.06,atk=.037,shape=[1.,.78,.66,.72],drift=.73)
    x.drum(45.91,-18.66,'floor',tun=.74)
    x.mark(45.91,'倒悬酆都')
    x.choir(45.63,'D2 A2 F3 A3 D4 F4',4.43,-28.66,n=9,syll='oa',v=.83,expr=[.38,.93,1.,.81],hall=.66,void=.41)
    x.strings(45.81,'D2 A2 F3 C4 E4 A4',4.24,-27.33,v=.68,atk=.52,expr=[.31,.92,1.,.84])
    x.horns(46.,[('D4',1.92),('C4',.67,-1.39),('A3',1.41,-.69),('G3',1.22),('F3',.73,-.91),('Eb3',2.,-.6)],-24.47,v=.74)
    x.sub(50.,'Eb1',3.93,-22.91,atk=.089)
    x.strings(49.89,'Eb2 Bb2 Eb3 G3 D4 G4',4.26,-26.77,v=.81,atk=.32)
    x.choir(49.91,'Eb3 G3 Bb3 D4 G4',4.14,-28.33,n=8,syll='aa',v=.86,expr=[.79,1.,.96,.81])
    x.drum(50.,-19.38,'earth',tun=.79)
    x.timp(51.71,'Eb3',-23.27)
    x.drum(52.33,-22.13,'throat')
    x.swell(54.01,3.1,-29.56,'cym',release=1.37)
def collision(x):
    x.mark(54.,'玻璃峡谷')
    x.sub(54.,'A1',5.97,-23.4,atk=.076)
    x.strings(53.96,'A1 E2 A2 G3 D4 E4',6.21,-26.76,trem=True,v=.86,atk=.166)
    rush(x,54.,6,'A2 E3 A3 D4',-23.91,True,True)
    x.brass(54.691,'A2 E3 A3',.81,-26.18,accent=True)
    x.brass(57.08,'D2 A2 D3',1.24,-26.21,accent=True)
    x.brass(58.41,'Eb2 Bb2 Eb3',1.31,-25.89,accent=True)
    x.drums(54.,[(0.,1.,'war'),(.7,-2.61,'throat'),(1.13,-1.13,'slap'),(2.,-.91,'war'),(3.09,.38,'earth'),(4.41,.81,'war'),(5.06,-4.12,'skin'),(5.81,.24,'war')],-18.3)
    x.mark(60.,'城池将合')
    x.drum(60.3,-18.94,'earth')
    x.drum(61.5,-20.13,'war')
    x.drum(63.,-22.23,'throat')
    x.note(60.,'cb~','D2',3.34,-26.16,v=.73,expr=[1.,.71,.31])
    x.note(60.1,'vn~','A5',3.27,-30.57,v=.87,atk=.21,expr=[.41,.91,.21])
    x.note(60.04,'bell','A3',3.64,-26.42,hall=.57,void=.27)
    x.swell(63.81,4.71,-26.8,'gong',release=.116)
    # f8448. Pull the high band back for the vertical impact. The street and the sky share one downbeat.
    x.mark(64.,'合城')
    x.drum(64.,-13.62,'giant',tun=.784,hall=.38,void=.18)
    x.timp(64.,'D2',-20.41,dt=.016)
    x.sub(64.,'D1',3.93,-19.98,atk=.015,level=1.19,drift=1.57,shape=[1.,.82,.71,.61])
    x.gong(64.,-23.71,'ff_hard',.535,pan=-.23,d=4.76)
    x.crash(64.02,-25.23,'fff_loose_2',.78,pan=.31)
    x.brass(64.,'D2 A2 D3 F3 A3 D4',3.97,-25.03,v=.97,accent=True,expr=[1.,.77,.86,.84])
    x.strings(63.926,'D2 A2 F3 A3 D4 F4 A4',4.27,-26.48,v=.91,atk=.137)
    x.choir(63.91,'D2 A2 D3 A3 D4 F4 A4',4.27,-27.86,n=9,syll='aa',v=.95,expr=[1.,.96,.81,.87])
    x.drum(67.14,-19.04,'throat')
    x.sub(68.,'Bb1',2.21,-22.03,atk=.044)
    x.sub(70.,'A1',2.17,-22.41,atk=.057)
    x.strings(67.91,'Bb1 F2 D3 A3 D4 F4',2.31,-26.37,atk=.123,v=.87)
    x.strings(69.93,'A1 E2 A2 D3 E4 G4',2.21,-26.13,atk=.132,v=.89)
    x.choir(68.,'Bb2 F3 Bb3 D4 F4',2.17,-28.21,n=8,v=.93,syll='oa')
    x.choir(70.,'A2 E3 A3 C#4 E4',2.08,-28.11,n=8,v=.91,syll='ao')
    x.note(70.,'hn','C#4',1.74,-26.14,v=.89)
    x.horns(67.99,[('D4',1.28),('C4',.71,-.41),('A3',1.66,-.54)],-23.14,v=.87)
    x.drums(68.,[(.47,0,'war'),(1.31,-2.26,'throat'),(2.,.63,'earth'),(3.41,-1.08,'skin')],-19.4)
    invocation(x,72.,-15.27,tun=.92,widen=1.36)
    x.note(72.,'cb~','D2',6.87,-26.94,v=.86,expr=[.84,.64,.51,.87,1.08])
    x.swell(79.98,4.31,-27.81,'cym',release=1.37)
    x.brass(78.93,'A2 E3 A3',.74,-26.91,v=.81,accent=True)
def play(x):
    lift(x);climb(x);collision(x)
