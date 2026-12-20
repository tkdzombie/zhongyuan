"""山城. Bowing in groups of three, three and two against pairs of wheels."""
from stage import *

def bridge(x):
    # Slurs span the cuts. The first 10 beats get progressively shorter bow attacks.
    x.mark(0.,'城市的脉搏')
    for j,(b,d,chord,bass,walk,g) in enumerate([
      (0,4,'D2 A2 F3 C4 E4 A4','D1','D3 A3 C4 D4 F4',-27.4),
      (4,4,'Bb1 F2 D3 F3 A3 C4','Bb1','Bb2 F3 A3 C4 D4',-28.),
      (8,2,'C2 G2 E3 G3 C4 D4','C2','C3 G3 C4 D4 G4',-27.5),
      (10,3,'G2 D3 A3 Bb3 F4','G1','G2 D3 A3 Bb3 D4',-27.8),
      (13,3,'A1 A2 E3 D4 G4','A1','A2 E3 G3 A3 D4',-27.45),
      (16,4,'D2 A2 F3 E4 A4','D1','D3 A3 C4 D4 E4',-27.),
      (20,4,'Bb1 F2 Bb2 D3 A3 D4','Bb1','Bb2 D3 F3 A3 D4',-26.9)]):
        notes=walk.split()
        x.strings(b-.06,chord,d+.09,g,expr=[.67,1.,.84,.93],v=.58,atk=.38 if j<4 else .19,hall=.42)
        x.sub(b,bass,d-.05,g+4.02,atk=.089,rel=.226,shape=[1.,.84,.63,.71])
        pat=([0,2,3,1,2,4,3,2],[0,2,3,4,2,3,1,2],[0,2,3,4],[0,2,4,1,2,3],[0,1,3,2,3,4],[0,2,3,1,2,4,3,1],[0,1,3,2,4,3,1,3])[j]
        for k,i in enumerate(pat):
            accent=k in (0,3,6)
            a=(0. if accent else -2.9)+x.r.uniform(-.54,.54)
            x.note(b+k*.5,'vc.',notes[i],.41 if accent else .293,-25.7+a,pan=.31,v=.43,hall=.267,rel=.082)
            if j in (0,1,3):
                x.note(b+k*.5,'hp',midi(notes[i])+12,1.66,-30.3+a,pan=-.45,v=.48,hall=.39)
            if b>=8:
                x.note(b+k*.5+.25,'va.',midi(notes[i])+12,.23,-30.3+a,pan=-.17,rel=.074,hall=.27)
            if accent:
                x.drum(b+k*.5,-25.43+(1 if j>2 else 0.),'lo',pan=-.27,tun=.84)
                x.note(b+k*.5,'cb.',midi(bass) if midi(bass)>=29 else midi(bass)+12,.54,-24.7,pan=.04,hall=.32)
            if j>=3 and not k%2:
                x.note(b+k*.5,'pi',midi(notes[i])+12,.65,-29.5+a,pan=-.43,v=.44,lp=7100)
        if j in (2,3,4,5):
            x.timp(b,notes[0],-25.1,pan=.177,dur=1.68)
    x.drum(0.,-19.8,'earth')
    x.gong(.01,-32.,'mp',speed=.611,d=8.31,pan=.24)
    x.swell(1.472,2.16,-31.,release=1.9)
    x.roll(1.374,'zheng','D3 A3 D4 E4 A4',.19,3.24,-24.2,v=.31,pan=-.36,lp=7710,void=.29)
    # The river forms a broad answering phrase, in the register below the erhu.
    tune=[('A3',1.,-2.),('D4',2.),('C4',1.2,-1.),('G3',.8,-1.86),('A3',3.19,-.4),('G3',.81,-1.52),('E3',1.,-1.8),('G3',2.0,-1.1),('A3',.97,-.5),('D4',1.03,-.35),('C4',1.,-1.4),('A3',1.96,-2.5)]
    x.line(1.01,'vc',tune,-23.4,v=.7,length=.98,atk=.164,hall=.42,pan=.24)
    x.line(1.,'hn',tune,-26.9,v=.55,length=.967,atk=.096,hall=.43,pan=-.27)
    x.line(3.91,'vn',[('F5',2.17),('E5',1.),('D5',.91),('C5',2.02),('Bb4',1.31),('D5',1.79),('C5',1.23),('A4',1.6)],-28.3,leg=True,v=.47,atk=.23,hall=.4,pan=-.45)
    x.mark(10.,'玻璃楼间')
    x.drums(9.,[(0,0,'slap'),(.49,-3,'hand'),(1,2,'earth'),(2.5,-2,'slap'),(3.12,-6,'rim'),(4,1,'war'),(5.57,-2,'skin'),(6.52,-3,'throat')],-21.6)
    x.roll(9.513,'hp','A5 F5 E5 D5 A4 G4 F4 D4 C4 A3 G3',.698,1.6,-25.8,cres=.31,hall=.51,pan=-.47)
    x.swell(16.,4.31,-31.,'gong',pan=.31,release=1.73)
    x.mark(16.,'桥内')
    x.horns(16.,[('D4',1.4),('E4',.6,-1.9),('F4',1.52),('E4',.51,-.75),('D4',1.48,-.29),('C4',.54,-1.6),('A3',1.76,-2.4)],-25.39,v=.72)
    x.drums(16.,[0,(1.5,-3,'throat'),(3.,-3.5,'slap'),(3.5,-7,'slap'),(4.,.5,'war'),(5.,-4,'throat'),(5.5,-5,'slap'),(6.,-2.8,'throat'),(7.,-2.2,'slap'),(7.5,-3.3,'skin')],-19.1)
    x.crash(16.,-30.,'mp_loose',.87,d=3.5)
    x.note(19.27,'zheng','F5',2.6,-29.6,pan=-.47,bend=188,touch=8)
    x.strings(21.05,'F4 A4 C5',2.86,-28.6,atk=.22,v=.74,trem=True,expr=[.32,.74,1.,1.2])
    x.swell(23.97,3.1,-28.75,pan=-.13,release=.26)

def play(x):
    bridge(x)
    x.mark(24.,'轮缘，四次火星')
    x.drum(24.,-16.84,'floor')
    x.note(24.,'cb~','A1',3.87,-24.16,v=.58,expr=[.9,.93,1.,.86],hall=.23)
    x.strings(24.,'A2 E3 E4',3.91,-28.5,trem=True,atk=.25,expr=[.56,.93,.76,1.])
    x.timp(24.,'A2',-26.1,roll=True,dur=2.48,shape=[.43,.59,1.8])
    for j,t in enumerate((25.23,26.,26.44,27.46)):
        x.drum(t,-24.2+j*.89,'rim',pan=(-1)**j*.46,tun=.81-j*.037)
        x.drum(t,-23.35+j*.87,'throat',pan=-.18)
        x.perc(t,'Anvil_Hit1_v2_Sum',-34.31+j*.85,.36,.51+(.092*j),dt=.012,hall=.41)
    x.rattle(27.,1.,-29.,-23.24,.167,'skin')
    # Eight beats rise up the cables. The tuned harp strings follow their changing spacing.
    x.roll(27.65,'zheng','A2 C3 D3 F3 G3 A3 C4 D4 F4 G4 A4 C5 D5 F5 G5 A5 C6 D6',.789,2.56,-25.74,cres=4.2,pan=-.19,v=.38)
    x.mark(28.,'桥索')
    x.drum(28.,-16.2,'earth')
    x.crash(28.,-26.31,'ff_loose',1.,pan=-.18,d=4.5)
    x.strings(27.91,'D2 A2 F3 D4 E4 A4',4.13,-26.2,expr=[.81,1.,.85,.84],atk=.17)
    x.brass(28.,'D2 A2 D3 A3',3.67,-28.,accent=True,v=.77)
    x.sub(28.,'D1',3.83,-23.31,atk=.063)
    x.strings(31.88,'C2 G2 F3 C4 F4 A4',2.04,-28.2,atk=.23)
    x.strings(33.84,'Bb1 F2 A2 D3 C4 F4',2.21,-29.1,atk=.23)
    x.line(28.05,'vn',[('A4',.88,-1.11),('D5',1.83),('F5',.87,-.81),('E5',.4,-2.1),('C5',1.63,-.75),('D5',.44,-1.9),('A4',1.86,-2.)],-24.32,leg=True,v=.58,hall=.47,void=.14,pan=-.31)
    for k,(ch,b) in enumerate([('D4 A4 C5 D5 F5 E5 D5 A4',28.),('G3 C4 F4 G4 C5 D5 G5 F5',32.)]):
        for j,p in enumerate(ch.split()):
            x.note(b+j*.465,'hp',p,1.94,-26.33-j*.57,pan=-.52+.14*j,hall=.43)
    x.drums(28.,[(1.55,-2,'throat'),(3.,1,'lo'),(3.46,-1,'skin'),(4.,0,'war'),(6.,-3,'heart')],-22.3)
    x.perc(35.56,'BellTree_Stroke1_v1_Sum',-38.,.53,.71,dur=3.88,hall=.49,void=.27)
    # Under a red umbrella the rapid figure turns into a heartbeat.
    x.mark(36.,'江岸')
    x.sub(36.,'G1',5.86,-29.6,atk=.46)
    x.strings(35.82,'G2 D3 Bb3 F4 A4',6.4,-31.04,v=.28,atk=.74,expr=[.81,.89,.94,1.,.72],void=.24)
    x.roll(36.,'qin','G2 D3 A3 D4',.42,3.6,-23.6,pan=-.28,v=.39,void=.29)
    x.bamboo(36.21,[('D5',2.,0.,dict(slide=-114)),('C5',.53,-1.3,dict(leg=True)),('A4',1.24,-1.2,dict(leg=True)),('G4',1.9,-2.5,dict(fall=-58))],-24.3,pan=.1,void=.34,air=-17.2)
    x.drum(37.49,-28.7,'heart')
    x.drum(39.,-25.2,'lo',pan=.46)
    x.note(39.02,'pf','F4',3.21,-26.13,pan=-.12,lp=5430,hall=.48)
    x.note(40.93,'pf','D4',2.36,-26.8,pan=.14,lp=4640,hall=.48)
    x.strings(41.7,'A2 E3 G3 C4 D4',6.26,-31.96,v=.27,expr=[.52,1.,.76,.47],atk=.42)
    x.note(42.03,'zheng','A3',3.58,-27.6,pan=-.2,v=.34,touch=9,lp=5690,hall=.47)
    x.note(42.86,'zheng','C4',2.14,-29.,pan=-.16,v=.37,bend=[(0.,0),(.24,0),(.38,194),(.69,207),(.91,192),(1.14,193)],hall=.51)
    x.note(44.8,'hp','E4',2.4,-29.,pan=-.29,hall=.49,void=.31)
    x.note(45.56,'vc','E3',2.15,-28.5,pan=.11,atk=.164,expr=[.29,1.07,.93,.66],hall=.47)
    x.note(47.,'pf','A4',1.61,-25.2,pan=.15,lp=4560,void=.21)
    x.drum(47.97,-27.4,'heart',tun=.92)
    x.drum(48.46,-30.13,'heart',tun=1.07)
    x.note(48.07,'wind','A5',1.96,-37.3,lp=6730,hall=.62,void=.3)
    x.mark(49.78,'将熄')
    x.drum(49.78,-25.76,'heart',tun=.78)
    x.drum(50.63,-28.8,'heart',tun=.89)
    x.note(51.63,'stone','D6',4.44,-32.5,pan=.07,hall=.55,void=.53)
    x.note(51.69,'pf','D4',5.7,-24.21,lp=4520,pan=-.08,void=.25)
    x.note(52.9,'pf','A4',4.17,-25.2,lp=4610,pan=.12,void=.23)
    # Contact with the river. Four harmonics survive across the next cut.
    x.strings(53.77,'Bb1 F2 D3 A3 D4',4.2,-31.2,v=.24,atk=.91,expr=[.24,.72,1.,.84])
    x.roll(54.,'hp','Bb2 F3 C4 D4 F4',.56,3.81,-27.95,cres=2.4,hall=.5)
    x.bamboo(54.18,[('F4',1.5,-1.46,dict(slide=-71)),('G4',.74,-1.,dict(leg=True)),('A4',1.09,.1,dict(leg=True)),('C5',.29,-2.37,dict(leg=True)),('D5',1.36,0,dict(leg=True,slide=-77)),('C5',1.29,-1.6),('A4',1.46,-1.93,dict(fall=-78))],-24.84,pan=.14,air=-18.3)
    x.mark(57.78,'第一盏灯下水')
    x.note(57.78,'bowl','D5',7.1,-35.,pan=.13,hall=.47,void=.41)
    x.strings(57.73,'C2 G2 E3 G3 D4 F4',3.42,-31.,v=.35,atk=.46)
    x.strings(60.96,'A1 E2 A2 G3 C4 E4',3.17,-29.67,v=.41,atk=.41,expr=[.44,.71,.95,1.])
    for i,(b,p) in enumerate([(57.9,'C4'),(58.48,'D4'),(59.23,'G4'),(60.5,'C5'),(61.1,'A4'),(61.81,'E4'),(62.44,'A4'),(63.2,'C5')]):
        x.note(b,'zheng',p,3.62,-28.1-(i%3),pan=-.39+i*.071,v=.34,touch=7.,lp=7110,void=.26)
