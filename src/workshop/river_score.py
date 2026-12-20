"""一炷香 · a 24-bar return of the themes in 4/4 at 96, 15 frames to a beat."""
import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]/'score'))
from pageant import *
from music_h import EARTH
from music_d import invocation
import mastermix as mm
TEMP=Path(__file__).resolve().parents[2]/'cache/workshop'
def stage(kind='score',seed=112527):
    x=Pit(1,layer=kind,suffix='-river',seed=seed)
    x.length=count(HANDLE+60+TAIL)
    x.bars=96
    x.dry=np.zeros((x.length,2),'f')
    x.sends=[np.zeros_like(x.dry) for _ in range(3)]
    return x

def ripples(x):
    x.note(.24,'bowl','D5',7.7,-31.2,v=.28,pan=-.21,hall=.6,void=.31)
    x.roll(.37,'qin','D3 A3',.19,3.32,-23.84,pan=-.17,touch=15.,v=.42,hall=.54,void=.21)
    x.note(1.86,'zheng','D5',3.4,-25.4,pan=.27,bend=[(0,0),(.38,0),(.625,36),(.89,1)],v=.34,hall=.41,void=.19)
    x.note(3.47,'pf','E5',3.6,-28.31,pan=.25,v=.31,lp=4100,hall=.5)
    x.note(3.94,'pf','D5',4.1,-25.61,pan=.2,v=.43,lp=5100,hall=.56,void=.14)
    x.strings(1.89,'D2 A2 D3 A3 E4',6.26,-30.2,atk=1.12,v=.44,hall=.52,void=.17,expr=[.16,.53,.82,.93])
    x.bamboo(3.41,[('A4',.57,-1.3,dict(slide=-64)),('D5',1.96,.32,dict(leg=True,slide=-116)),('C5',.64,-.74,dict(leg=True)),('A4',1.21,-1.31,dict(fall=-71))],-22.79,v=.42,pan=-.13,air=-18.,hall=.46,void=.25)
    x.drum(8.,-21.7,'heart',tun=1.13,hall=.34)
    x.note(8.,'stone','G5',3.1,-29.76,v=.27,pan=-.21,hall=.48)
    x.sub(8.,'G1',4.26,-25.77,atk=.11)
    x.strings(7.926,'G2 D3 G3 Bb3 F4',4.267,-28.86,atk=.196,v=.52,hall=.43,expr=[.65,.96,.88,.63])
    x.strings(11.87,'A1 E2 A2 D3 G3 E4',4.26,-28.14,v=.61,atk=.21,expr=[.63,.77,.93,1.])
    for n,(off,k,d) in enumerate([(0,'G3',1.8),(.5,'D4',2.),(.77,'G4',1.57),(1.01,'Bb4',1.42),(1.5,'D5',1.33),(2.52,'A4',1.47),(3.23,'G4',1.29),(3.86,'E4',2.1),(4.77,'D4',1.7),(5.5,'A3',1.47),(5.96,'E4',1.46),(6.5,'A4',1.23),(6.77,'B4',1.43),(7.,'D5',1.57),(7.47,'E5',1.21)]):
        x.note(8+off,'hp',k,d,-26.21+(1.37 if n%3==0 else -.41),pan=(-.41 if n%2==0 else .34),hall=.5,void=.14)
        if n in [0,4,7,10,13]:
            x.note(8+off,'zheng',k,d*1.19,-26.5,v=.47,pan=.11,hall=.39,bend=28.)
    x.note(9.4,'hu','G4',1.377,-25.37,slide=-151,fall=-39,vib=17.,pan=.16,hall=.49)
    x.note(11.,'hu','D4',2.341,-24.8,slide=139,fall=-61,vib=21.,pan=.16,hall=.41)
    x.drum(11.,-25.73,'hand',-.38,tun=.81)
    x.drum(12.,-21.67,'floor',.11,tun=1.3)
    x.drum(13.,-23.61,'throat',-.33,tun=.97)
    x.sub(12.,'A1',3.98,-24.61,shape=[.61,.81,.94,1.])
    x.swell(15.96,3.85,-25.41,'cym',release=.73)
    x.rattle(14.38,1.42,-34.21,-23.31,step=.1667,typ='skin',pan=.31)

def drive(x,b,notes,level=-23.93,high=0):
    for i,k in enumerate(notes.split()):
        now=b+i*.5
        loud=(.71,-2.26,-1.09,.0,-.94,-2.41,.47,-2.63)[i%8]
        x.note(now,'vc.',k,.493,level+loud,v=.76,pan=.24,hall=.34)
        if i%8 in (0,3,6):x.note(now,'cb.',midi(k)-12,.471,level+loud+.29,v=.81,pan=.049,hall=.27)
        x.note(now+.24,'va.',midi(k)+12,.31,level+loud-3.+high,v=.69,pan=-.21,hall=.31)
        if i%4==2:x.note(now,'qin',midi(k)+12,.471,level+loud-2.11,v=.83,pan=.39,touch=23.,hall=.36)
        if i%2==1:x.drum(now,-34.+loud,'lo',pan=-.28,tun=.711)
def gates(x):
    x.drum(16.,-17.319,'earth',tun=1.04)
    x.gong(16.,-26.41,'mf',.69,d=5.1,pan=-.19)
    x.sub(16.,'D1',3.86,-21.96,atk=.057,shape=[1.,.86,.58,.91])
    x.strings(15.91,'D2 A2 D3 F3 A3 C4 E4',4.19,-28.17,v=.71,atk=.21)
    drive(x,16.,'D3 D3 A2 D3 F3 E3 D3 A2 Bb2 D3 F3 G3 A3 G3 F3 E3',-23.48)
    x.horns(16.,[('D4',1.49),('A3',.49,-1.63),('F4',1.47,.37),('E4',.54,-.31),('D4',2.19,.13),('C4',.6,-.47),('A3',1.14,-.71)],-23.57,v=.78)
    x.drum(17.5,-21.34,'skin',.31,tun=.81)
    x.drums(18.,[0.,(.79,-5.,'skin',.34),(1.,-2.,'throat',-.21),(1.5,-3.,'hand',-.27),(2.,2.,'giant',-.016),(3.5,-.71,'earth',.21),(4.,1.5,'war',-.17),(5.,-1.29,'skin',.34),(5.5,-.71,'throat',-.41)],-19.81)
    x.timp(20.,'Bb2',-21.86,pan=.3)
    x.sub(20.,'Bb1',1.91,-22.07,atk=.031)
    x.sub(22.,'A1',1.87,-22.76,atk=.031)
    x.brass(20.,'Bb1 F2 D3 F3',1.96,-26.21,accent=True)
    x.brass(22.,'A1 E2 A2 C#3',1.61,-25.37,accent=True)
    x.swell(24.,3.28,-25.2,'gong',release=.3)
    invocation(x,24.,-16.23,.967,1.23)
    x.gong(24.,-26.1,'ff',.617,d=5.31,pan=.16,lp=7990)
    x.bow(24.,'tb',[(0,'D3',1.53),(1.76,'Eb3',.73),(2.84,'A2',.89)],-23.63,pan=.28,v=.91,hall=.54)
    x.bow(24.,'hn',[(0,'D4',1.67),(1.76,'Eb4',.66),(2.87,'A3',.891)],-25.61,pan=-.27,v=.83,hall=.42)
    x.strings(23.86,'D2 A2 D3 Eb3 A3 D4',4.18,-28.13,trem=True,v=.67,atk=.22,hall=.47)
    x.strings(27.91,'D2 A2 D3 F3 A3 Eb4',4.,-27.56,trem=True,v=.78,atk=.23,hall=.47,expr=[.43,.63,.87,1.17])
    x.choir(27.71,'D2 A2 D3 A3 D4',4.16,-29.26,syll='ma',n=9,v=.73,expr=[.13,.47,.71,1.16],hall=.68,void=.37)
    x.note(28.,'bell','A3',6.,-29.11,pan=.24,v=.74,hall=.61,void=.26)
    x.gong(28.,-27.63,'ff_hard',.817,d=3.22,pan=-.47)
    x.rattle(30.,1.87,-34.,-21.6,step=.124,pan=.51)
    luo(x,31.,-27.1,True,p=-.26,speed=.93)
    x.swell(31.909,3.4,-23.97,'cym',release=1.51)

def towers(x):
    x.gong(32.,-24.93,'ff',.711,d=5.33,hall=.52)
    x.crash(32.,-24.3,'fff_loose',.89,d=4.57,pan=.39)
    x.drum(32.,-15.41,'giant',tun=.87,hall=.36)
    x.note(32.,'bell','D3',8.13,-29.17,pan=-.24,v=.76,hall=.46,void=.26)
    for i,(b,r,ch,br,v,d) in enumerate([
         (32.,'D1','D2 A2 D3 F3 A3 D4 F4 A4','D2 A2 D3 F3','D3 A3 D4 F4 A4',3.97),
         (36.,'Bb1','Bb1 F2 Bb2 D3 F3 A3 D4 G4','Bb1 F2 Bb2 D3','Bb2 F3 A3 D4 F4',1.97),
         (38.,'A1','A1 E2 A2 C#3 A3 E4','A1 E2 A2 E3','A2 E3 A3 C#4 E4',1.61)]):
        x.sub(b,r,d,-22.13-i*.37,atk=.044,shape=[1.,.89,.71,.86])
        x.strings(b-.131,ch,d+.167,-27.28,atk=.213,v=.77,expr=[.96,.84,1.,.74])
        x.brass(b,br,d,-26.21,accent=True,v=.86,expr=[1.,.91,.81,.61])
        x.choir(b-.12,v,d+.24,-27.92-i*.4,syll='oa',n=8,v=.81,expr=[.96,1.,.84,.59],hall=.57,void=.31)
    melody=[('D4',1.46),('A3',.54,-.86),('F4',1.53,.61),('E4',.47,-.27),('D4',1.18),('Bb3',.81,-.94),('A3',1.41,-.39)]
    x.horns(32.,melody,-22.71,v=.83,crown=-5.16)
    x.line(31.99,'vn',melody,-24.67,trans=12,pan=-.31,v=.8,leg=True,hall=.49)
    x.timp(34.,'D3',-21.4,pan=.32)
    x.drum(34.,-19.29,'war',tun=1.13,pan=.06)
    x.drums(35.,[0.,(.5,-2.,'rim',-.37),(1.,5.,'earth'),(2.5,1.,'hand',-.46),(3.,6.,'giant'),(4.,1.,'throat',.21)],-22.2,'skin',pan=.16,tun=.89)
    ban(x,38.,-30.41,p=.43)
    x.swell(39.53,1.94,-29.22,'gong',release=.12)

def reflection(x):
    x.note(40.,'pf','A4',4.93,-24.13,lp=4570,hall=.53,pan=-.137,void=.27)
    x.note(40.16,'pf','D3',5.31,-25.03,lp=3740,pan=-.24,hall=.52,void=.18)
    x.note(40.26,'bowl','D5',5.37,-33.71,pan=.35,hall=.51,void=.32,v=.19)
    x.sub(40.,'D1',3.86,-26.77,atk=.19,level=.639)
    x.line(40.49,'hu',[('A4',.84,-.19,dict(slide=-96)),('D5',1.86,.49,dict(slide=(-167,.191),leg=True)),('C5',.787,-1.,dict(leg=True)),('A4',1.39,-.37,dict(leg=True,slide=94)),('G4',.69,-.67,dict(leg=True)),('D4',1.67,-.89,dict(leg=True,fall=-53))],-22.72,pan=.14,hall=.48,void=.27,vib=19.,lp=6760)
    x.strings(40.,'D2 A2 D3 A3 E4',4.27,-30.81,atk=.77,v=.37,hall=.51,expr=[.14,.42,.97,.79])
    x.roll(43.991,'qin','G3 D4 G4',.241,2.48,-24.31,pan=-.27,v=.41,touch=9.,hall=.48)
    x.strings(43.77,'G2 D3 G3 B3 E4',4.51,-29.34,atk=.487,v=.51,hall=.46,expr=[.41,.81,.94,.84])
    x.note(46.,'stone','D6',3.16,-29.67,v=.26,pan=.21,hall=.57,void=.26)
    x.roll(46.11,'hp','G3 B3 D4 E4 G4 A4 B4 D5',1.764,2.6,-26.71,pan=-.36,hall=.41)
    x.swell(47.99,3.13,-28.91,'cym',release=.69)

def fan(x):
    x.drum(48.,-18.67,'floor',tun=.847)
    x.gong(48.,-28.26,'mf',.64,pan=.177,d=4.7)
    x.sub(48.,'B1',4.,-24.13,atk=.076,shape=[1.,.84,.67,.86])
    x.strings(47.91,'B1 F#2 D3 A3 D4 F#4 A4',4.21,-28.1,v=.67,atk=.26,hall=.39)
    x.choir(48.,'B2 F#3 A3 D4 E4',4.16,-30.53,n=8,syll='ua',v=.64,hall=.59,void=.24,expr=[.41,.84,.94,.63])
    x.bamboo(48.07,[('D5',.93),('E5',.52,-.83,dict(leg=True)),('F#5',1.46,.1,dict(leg=True,slide=-83)),('A5',.74,-.21,dict(leg=True)),('B5',.26,-2.08,dict(leg=True)),('A5',1.37,.06,dict(leg=True)),('E5',1.67,-1.17,dict(leg=True,fall=-54))],-24.3,air=-19.,vib=11.7,pan=.16,hall=.51,void=.16)
    x.note(49.,'stone','F#5',2.69,-30.71,pan=.34,v=.41,hall=.54,void=.32)
    x.roll(49.43,'zheng','B3 D4 F#4 B4 D5 F#5',.58,1.93,-27.21,pan=-.27,v=.63,touch=13.,hall=.46)
    x.drum(50.,-22.28,'earth',.18,tun=1.14)
    x.note(50.,'bell','D4',5.14,-29.67,pan=-.17,void=.13,hall=.56)
    x.timp(51.47,'A2',-25.47,dt=.014)
    x.drum(52.,-18.77,'war',pan=-.11,tun=.89)
    x.sub(52.,'A1',3.84,-22.96,atk=.067)
    x.strings(51.91,'A1 E2 A2 D3 G3 D4 A4',2.19,-28.41,atk=.22,v=.71,expr=[.69,.83,.86,1.])
    x.strings(53.88,'A1 E2 A2 C#3 A3 E4 G4',2.21,-27.93,atk=.19,v=.81,expr=[.7,.91,1.,1.14])
    x.choir(52.11,'A2 E3 A3 D4 E4',3.98,-29.8,syll='ua',v=.66,n=8,expr=[.11,.51,.86,1.25])
    x.bow(52.,'hn',[(0,'D4',1.71), (1.94,'C#4',1.91)],-24.37,v=.73,pan=-.23)
    x.drum(53.51,-23.13,'rim',pan=.27,tun=.75)
    x.drums(54.,[0.,(.72,-3.4,'hand',-.38),(1.,-1.93,'throat',.37),(1.51,-.19,'skin',-.39)],-19.27,'earth',tun=.914)
    x.roll(54.53,'hp','A2 E3 A3 D4 E4 A4 B4 D5 E5 A5 B5 D6',1.41,2.26,-25.84,pan=-.34,hall=.44)
    x.swell(55.969,3.18,-24.74,'cym',release=2.14)
    x.swell(55.95,2.67,-26.76,'gong',pan=.26,release=.17)
    x.timp(55.,'A2',-25.6,roll=True,dur=.96,shape=[.14,.47,.83,1.21],pan=.28)

def mass(x,b,r,d,st,br,v,g,syll='oa',kick=True,alto=False):
    x.sub(b,r,d,-21.96+g,atk=.041,rel=.28,shape=[.97,.68,.81,.76])
    x.strings(b-.136,st,d+.227,-27.53+g,atk=.228,v=.81,expr=[.94,.89,.99,.81],hall=.43)
    x.brass(b,br,d-.14,-26.13+g,v=.87,accent=kick,expr=[1.,.86,.91,.67])
    x.choir(b-.13,v,d+.19,-27.79+g,syll=syll,n=8 if alto else 10,v=.84,hall=.58,void=.304,expr=[.88,1.,.91,.69])
    if kick:x.drum(b,-16.37+g,'giant',tun=.886+.074*(int(b//2)%3),hall=.363,void=.14)

def exalt(x):
    x.gong(56.,-24.13,'ff',.683,pan=-.27,d=5.3)
    x.crash(56.,-24.58,'fff_loose',.921,pan=.31,d=4.8)
    x.note(56.,'bell','D3',8.16,-29.36,pan=-.17,v=.68,hall=.51,void=.23)
    mass(x,56.,'D1',4.,'D2 A2 D3 F#3 A3 D4 E4 A4','D2 A2 D3 F#3 A3','D3 F#3 A3 D4 F#4 A4',.16,'aa')
    mass(x,60.,'G1',2.,'G2 D3 G3 B3 D4 G4','G2 D3 G3 B3','G2 D3 G3 B3 D4 G4',-.78,'ao')
    mass(x,62.,'F#1',2.,'F#2 A2 D3 A3 D4 E4','F#2 A2 D3 A3','A2 D3 A3 D4 F#4',-.84,'aa',False)
    x.horns(56.,EARTH,-22.53,v=.84,crown=-4.93)
    x.line(55.963,'vn',EARTH,-24.12,trans=12,pan=-.36,leg=True,v=.79,hall=.43)
    reed(x,56.07,EARTH,-27.91,trans=12,pan=.21,push=.69)
    x.timp(58.,'D3',-21.37,pan=.3)
    x.drums(57.5,[0.,(.5,3.2,'war',-.13),(1.5,-.13,'hand',-.38),(2.,1.34,'throat',.41),(4.,3.47,'earth',-.16),(4.5,.37,'skin',.36),(5.5,4.1,'war',.07)],-21.3,'skin',pan=.29,tun=.873)
    x.bow(60.,'hp',[(0,'B5',1.53),(.38,'G5',1.43),(.66,'D5',1.46),(.89,'B4',1.73),(1.25,'G4',1.57),(1.46,'D4',1.38),(1.61,'B3',1.34),(1.81,'G3',1.14)],-27.11,pan=-.41,hall=.54)
    x.swell(64.,2.68,-25.06,'gong',pan=-.37,release=.41)
    x.rattle(62.84,.97,-32.77,-22.69,step=.122,typ='skin',tun=.76)
    mass(x,64.,'Bb1',4.,'Bb1 F2 Bb2 D3 A3 D4 F4','Bb1 F2 Bb2 D3 F3','Bb2 F3 A3 D4 F4',.01,'oa')
    x.gong(64.,-24.73,'ff_hard',.674,d=6.3,hall=.56,void=.29)
    x.crash(64.,-25.81,'ff_loose',.766,d=3.7,pan=.34)
    x.horns(64.,[('F4',1.54),('D4',.46,-1.11),('A4',1.49,.31),('G4',.51,-.63),('E4',1.87,-.29),('C#4',1.39,-.64)],-22.89,v=.84)
    drive(x,64.,'Bb2 D3 F3 A3 G3 F3 D3 F3 A2 E3 A3 C#3 E3 D3 C#3 A2',-24.87,.51)
    x.drum(65.49,-20.07,'skin',pan=-.44)
    x.drum(66.,-18.19,'war',pan=.31,tun=.89)
    x.timp(66.,'Bb2',-22.03,dt=.014,pan=-.14)
    x.roll(67.39,'zheng','F3 Bb3 D4 F4 A4 D5 F5',.57,1.41,-26.43,pan=-.27,v=.81)
    mass(x,68.,'A1',3.73,'A1 E2 A2 C#3 E3 A3 D4','A1 E2 A2 E3','A2 E3 A3 E4 G4',-.26,'ao')
    x.drums(68.,[(.48,-2.41,'skin',-.39),(1.,1.61,'throat',.21),(1.51,-1.71,'rim',.36),(2.,3.14,'earth',.12),(2.56,-2.13,'hand',-.45),(3.,1.76,'war',-.27),(3.5,-.6,'skin',.34)],-19.54,tun=.849)
    x.note(70.,'bell','A3',6.4,-26.87,v=.91,pan=.31,hall=.56,void=.27)
    x.swell(71.91,3.21,-24.93,'cym',release=1.69)
    x.timp(71.11,'A2',-22.63,dur=.88,roll=True,shape=[.21,.59,1.],pan=-.29)

def crest(x):
    mass(x,72.,'B1',4.,'B1 F#2 B2 D3 A3 D4 F#4','B1 F#2 B2 D3 F#3','B2 D3 F#3 B3 D4 F#4',.21,'aa')
    x.gong(72.,-24.61,'ff',.73,pan=.23,d=4.6)
    x.crash(72.,-25.91,'ff_loose',.96,pan=-.24,d=4.3)
    x.drums(72.,[(.74,-3.2,'hand',.31),(1.,-.73,'skin',-.27),(1.5,2.,'war',.34),(2.,1.,'throat',-.39),(3.,1.34,'earth',-.18),(3.51,-2.,'rim',.43)],-19.47,tun=.89)
    luo(x,73.5,-27.41,False,-.43,.73)
    mass(x,76.,'G1',2.,'G2 D3 G3 B3 D4 A4','G2 D3 G3 B3','G2 D3 G3 B3 D4 G4',-.31,'ao')
    mass(x,78.,'A1',1.55,'A1 E2 A2 C#3 A3 E4','A1 E2 A2 E3','A2 E3 A3 C#4 E4',.16,'ua')
    phrase=[('B3',.78,-.31),('D4',.71,-.59),('F#4',1.51,.41),('A4',1.,.19),('B4',1.17,.42),('A4',.83,-.16),('E4',1.09,-.3),('A4',.63,-.26)]
    x.horns(72.,phrase,-23.56,v=.89)
    x.line(71.967,'vn',phrase,-24.24,v=.87,leg=True,trans=12,pan=-.39,hall=.47)
    reed(x,72.01,phrase,-26.31,trans=12,pan=.27,push=.86)
    x.drums(76.75,[0.,(.27,1.8,'war',.19),(.73,-1.,'throat',-.37),(2.,-.17,'skin',.27),(2.3,-.31,'hand',-.31)],-20.37,'rim',.31)
    x.swell(79.711,3.57,-23.92,'gong',release=.09)
    x.swell(79.83,2.03,-27.43,'cym',pan=.33,release=.18)
    x.roll(78.11,'hp','A2 E3 A3 D4 E4 A4 B4 D5 E5 A5 B5 D6 E6',1.42,2.18,-25.19,pan=-.38,hall=.51)
    mass(x,80.,'D1',4.16,'D2 A2 D3 F#3 A3 D4 E4 A4 D5','D2 A2 D3 A3','D3 F#3 A3 D4 F#4 A4 D5',.81,'aa')
    x.crash(80.,-23.94,'fff_loose',.867,d=5.47,hall=.55,void=.21)
    x.gong(80.,-24.79,'ff',.61,-.34,d=7.17,hall=.53,void=.27)
    x.note(80.,'bell','D3',9.01,-27.84,v=.91,pan=.27,hall=.56,void=.34)
    x.timp(80.,'D2',-21.37,dt=.017,pan=-.21)
    x.timp(82.,'D3',-22.84,dt=.014,pan=.19)
    x.drum(82.,-18.23,'war',pan=.04,tun=.84,hall=.44)
    x.drum(83.5,-20.36,'skin',pan=.41,tun=.94)
    x.drum(84.,-17.93,'earth',pan=-.14,tun=.89,hall=.43,void=.19)
    x.sub(84.,'G1',2.29,-24.41,atk=.074)
    x.strings(83.91,'G2 D3 G3 B3 D4 G4',2.36,-27.26,v=.73,atk=.231,expr=[.93,1.,.76,.27],rel=.417)
    x.choir(83.89,'G2 D3 G3 B3 D4 G4',2.21,-28.1,syll='ao',n=8,expr=[.88,1.,.61,.21],hall=.61,void=.29)
    home=[('A3',.66,-1.26),('D4',1.71,.31),('B3',.49,-.63),('A3',1.14,-.51),('G3',.76,-.83),('D3',1.59,-1.21,dict(expr=[.79,.96,.67,.21]))]
    x.horns(79.34,home,-22.71,v=.86,crown=-4.2)
    x.line(79.311,'vn',home,-24.4,trans=24,pan=-.38,v=.87,leg=True,hall=.43,void=.19)
    x.bamboo(79.34,home,-24.93,trans=12,leg=True,pan=.1,hall=.46,void=.21)
    x.note(86.07,'bowl','D5',4.1,-33.2,v=.31,pan=.31,hall=.51,void=.27)
    x.swell(87.94,1.84,-31.47,'gong',pan=-.17,release=.37)

def end(x):
    x.sub(88.,'D1',5.93,-22.51,atk=.073,rel=.39,shape=[1.,.91,.84,.53,.31])
    x.drum(88.,-18.44,'floor',tun=.86,hall=.42,void=.17)
    x.gong(88.,-28.36,'mf',.634,d=4.63,pan=-.24,hall=.46,void=.31,lp=8110)
    x.note(88.,'qin','D3',4.17,-23.24,v=.43,pan=-.19,hall=.46,void=.31,touch=13.)
    x.note(88.,'stone','D6',4.47,-30.62,v=.37,pan=.36,hall=.58,void=.37)
    x.strings(87.82,'D2 A2 D3 F#3 A3 E4 A4',5.36,-28.23,v=.61,atk=.31,expr=[.71,.91,.86,.63,.21],hall=.47,void=.21,rel=.89)
    x.choir(87.91,'D3 F#3 A3 D4 F#4',4.54,-30.26,v=.57,syll='ou',n=8,expr=[.73,.96,.81,.51,.13],hall=.63,void=.37)
    x.roll(88.037,'pf','D3 A3 D4 F#4 A4',.179,4.74,-25.47,pan=.093,v=.49,hall=.49,void=.21,lp=5840)
    x.note(90.,'pf','D5',3.69,-24.36,v=.38,pan=.14,hall=.51,void=.17,lp=4710)
    x.note(90.91,'pf','B4',2.41,-26.67,v=.31,pan=.036,hall=.43,lp=4260)
    x.note(91.49,'hp','A4',2.43,-26.03,v=.51,pan=-.27,hall=.49)
    x.note(92.39,'pf','D4',3.46,-25.71,v=.33,pan=-.14,hall=.51,void=.24,lp=4110)

def printmaster(y,slug='music',target=-16.2):
    mm.D=60
    mm.polish(y,'stereo')
    old=mm.integrated(mm.weighted(y))
    y*=db(target-old)
    pk,red,job=mm.guard(y,-1.961)
    print('source',round(old,2),'peak',round(pk,2),'reduction',round(red,2),'time',round(job*100,2),'%',flush=True)
    print('levels',logamp(np.sqrt((y.reshape(12,-1)**2).mean(axis=1))).round(1),flush=True)
    mm.quantize(y,TEMP/(slug+'.wav'))
def picture(x):
    y=x.render(monitor=False)[count(HANDLE):count(HANDLE+60.)].copy()
    assert y.shape==(SR*60,2)
    return y
def balance(y):
    # Preserve an intimate opening and the two breaths on either side of the crossing.
    env=[(0,.9),(4.,1.6),(8.,1.46),(12.,.93),(15.86,.14),(22.,-.1),(24.,-.23),(25.,.19),(30.,.1),(32.,-.24),(39.,-.17),(40,.67),(44.,1.19),(47.,1.1),(48.,.17),(52.,0.),(55.79,-.17),(56.,-.5),(62.,-.3),(64.,.09),(68.,.09),(72.,-.13),(79.,-.4),(80.,-.66),(83.,-.26),(86.,.23),(88.,.24),(92.,.81)]
    y*=db(np.interp(np.arange(len(y))/(.625*SR),*zip(*env)))[:,None].astype('f')
    return y
if __name__=='__main__':
    x=stage()
    for f in (ripples,gates,towers,reflection,fan,exalt,crest,end):
        f(x)
        print(f.__name__,round(time.perf_counter()-x.tmark,2),flush=True)
    y=balance(picture(x))
    sf.write(TEMP/'score_60.float.wav',y,SR,'FLOAT')
    printmaster(y)
