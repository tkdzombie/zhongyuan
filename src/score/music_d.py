"""开关. Bowed metal becomes an enormous eight-stroke drum call, heard again above the city in I."""
from stage import *
CALL=[(0.,0.),(2.,-1.06),(3.,-2.74),(4.,.61),(5.5,-1.83),(6.,.16),(7.,-.58),(7.5,-1.37)]

def response(x,b,g,shift=0):
    # A fourth falls, a forbidden semitone answers it. Doubled in the contrabass octave.
    for i,(off,key,d,a) in enumerate([(0,'D3',1.69,0.),(1.78,'Eb3',.91,-.54),(2.89,'A2',1.22,-1.6)]):
        pitch_=midi(key)+shift
        x.note(b+off,'tb',pitch_,d,g+a,v=.91,hall=.48,pan=.31,rel=.173)
        x.note(b+off,'hn',pitch_+12,d,g+a-3.7,v=.89,hall=.46,pan=-.34,rel=.181,dt=.021)
        x.note(b+off,'tu',pitch_-12,d,g+a-.86,v=.88,hall=.35,pan=.071,rel=.147)
        x.note(b+off,'tb.',pitch_,d*.51,g+a-4.72,v=.89,hall=.47,pan=.159)
def invocation(x,b,g=-15.49,tun=1.,widen=1.):
    for i,(offset,trim) in enumerate(CALL):
        now=b+offset
        x.mark(now,'雷鼓 '+str(i+1))
        side=[-.11,.21,-.19,.07,-.31,.29,-.12,.15][i]*widen
        size=tun*[.937,1.,1.12,.91,1.11,.98,.93,1.12][i]
        x.drum(now,g+trim,'giant' if i in (0,3,5,6) else 'earth',pan=side,tun=size,hall=.37,void=.104)
        x.timp(now,'D3' if i in (2,4,7) else 'D2',g+trim-6.4,dt=.014,dur=.914,pan=-side)
        x.drum(now,g+trim-9.34,'skin',pan=-.45 if i%2 else .47,tun=size*.682,dt=.034,hall=.5)
        x.drum(now,g+trim-8.92,'throat',pan=.51 if i%2 else -.56,tun=size*.931,dt=-.021,hall=.41)
        if i in (0,3):
            x.sub(now,'D1',1.01,g+trim-5.01,shape=[1.,.76,.43,.09],atk=.008,rel=.14,level=1.36,drift=1.49)

def play(x):
    # A coin descends slowly through the water. The bells of the closed gate are muffled.
    x.mark(0.,'沉钱')
    x.sub(-.05,'D1',8.86,-27.02,shape=[.81,.43,.53,.99])
    x.note(.13,'bowl','A4',9.41,-36.92,pan=.17,lp=1560,hall=.76,void=.54,far=.43)
    x.note(.08,'cb~','D2',12.34,-29.56,v=.22,pan=.15,atk=1.16,hall=.51,void=.31,lp=1320,expr=[.39,.68,1.,.91])
    x.note(3.91,'bs','A2',3.91,-30.4,v=.28,pan=-.16,atk=.46,hall=.6,void=.23,lp=1010)
    x.note(6.01,'bs','Eb3',2.01,-31.,pan=.25,v=.26,atk=.216,hall=.58,void=.37,lp=1860)
    x.gong(7.98,-34.8,'pp',.439,.31,d=3.25,rev=True,lp=2900)
    x.note(8.01,'bell','D2',12.05,-28.8,v=.21,pan=-.17,hall=.48,void=.46,far=.23,lp=1801)
    x.choir(7.92,'D2 A2 D3',7.54,-31.9,syll='mu',n=6,expr=[.21,.68,.84,1.1],v=.28,hall=.54,void=.44,far=.26,lp=1360)
    x.sub(8.0,'D1',8.26,-26.1,atk=.04,level=1.1,drift=.54)
    x.drum(12.,-24.6,'heart',tun=.712,hall=.43,void=.27)
    x.strings(12.,'D2 A2 Eb3 D4',8.,-29.96,expr=[.27,.53,.74,1.16],v=.66,atk=.61,trem=True,hall=.52,void=.29)
    x.swell(19.87,8.17,-26.31,'gong',release=3.34)
    x.timp(13.59,'D3',-23.77,dur=2.659,roll=True,shape=[.09,.18,.46,1.])
    x.note(16.,'hn','D3',3.9,-25.32,v=.68,expr=[.26,.73,1.,.99],pan=-.34)
    x.note(17.07,'tb','A2',2.86,-25.3,v=.71,expr=[.16,.74,1.,1.23])
    x.drums(18.,[(0.,-1.),(1.,-2.41,'slap'),(1.51,-4.2,'skin')],-21.42,'throat')
    # Arrival on the other shore.
    x.mark(20.,'关城初见')
    x.drum(20.,-15.87,'giant',tun=.919)
    response(x,20.,-21.92)
    x.sub(20.,'D1',4.,-20.61,drift=.96,atk=.027)
    x.strings(19.88,'D2 A2 D3 A3 D4',4.17,-26.61,atk=.148,v=.79,expr=[1.,.81,.73,.61])
    x.gong(20.,-24.6,'ff_hard',.571,pan=-.28,d=5.61,hall=.42)
    x.crash(20.,-27.64,'fff_loose_2',.691,pan=.42,d=2.91)
    x.choir(19.96,'D2 A2 D3 A3',3.74,-27.51,syll='ao',v=.86,n=8,expr=[1.,.93,.71,.47],hall=.47,void=.28)
    x.drum(23.81,-20.07,'skin',pan=.37,tun=.69)
    x.drum(24.,-17.1,'earth',tun=.83)
    x.sub(24.,'Eb1',3.78,-21.46,atk=.08)
    x.brass(24.,'Eb2 Bb2 Eb3 G3',3.72,-25.3,accent=True,v=.9,expr=[1.,.81,.69,.44])
    x.choir(24.,'Eb2 Bb2 G3 Bb3',3.57,-27.82,syll='oo',v=.76,n=8,expr=[.94,1.04,.78,.57])
    x.strings(23.93,'Eb2 Bb2 Eb3 G3 D4',4.19,-27.89,trem=True,v=.81,atk=.187)
    x.drums(24.,[(.42,-4.2,'throat'),(1.55,-4.7,'hand'),(2.,0,'war'),(2.91,-3.5,'skin'),(3.46,-2.63,'skin')],-20.8)
    x.roll(27.19,'pi','D5 C5 A4 G4 F4 D4 C4 A3 G3 D3',.72,.87,-25.66,v=.69,pan=.34)
    # The door studs, the eye and the ring. Three increasingly long anacrusis gestures.
    x.mark(28.,'门钉')
    for k in range(6):
        p=[50,51,57,50,51,57][k]
        x.note(28.+k,'vcp',p,.73,-23.9,pan=.34,v=.83,hall=.32)
        x.note(28.+k,'pi',p+12,.73,-25.43,pan=-.33,v=.86,hall=.47)
        x.note(28.5+k,'va.',p+7,.39,-28.7,pan=.08,v=.82,hall=.33)
        x.drum(28.+k,-21.72-(k%2)*1.9,'lo' if k%3 else 'hi',pan=-.36+.131*k,tun=.78)
        if k%2==0:x.drum(28.+k,-22.1,'throat',pan=.26)
    x.strings(28.,'D2 A2 Eb3 A3',5.96,-28.29,trem=True,atk=.132,v=.67)
    x.sub(28.,'D1',6.,-25.67)
    x.note(31.97,'hn','A3',3.85,-25.3,v=.72,atk=.21,expr=[.28,.72,1.,.81])
    x.gong(35.988,-25.43,'f',.534,.16,d=2.41,rev=True)
    x.note(34.,'vn~','Eb5',2.08,-31.94,atk=.39,expr=[.31,.91,1.26],pan=-.3)
    x.mark(36.,'兽睛')
    x.drum(36.,-16.47,'giant',tun=.89)
    x.brass(36.,'D2 A2 D3 Eb3',1.53,-24.17,v=.91,accent=True,expr=[1.,.88,.32])
    x.sub(36.,'D1',3.43,-22.41,atk=.021,drift=.73)
    x.gong(36.,-27.11,'f',.47,pan=.12,d=3.18,lp=6190)
    x.choir(36.,'D2 A2 D3 Eb3',2.38,-30.03,n=7,v=.71,syll='au',expr=[1.,.84,.27])
    x.note(37.28,'bowl','Eb4',5.81,-32.72,v=.47,hall=.52,void=.34)
    x.note(38.12,'bs','A2',2.37,-28.21,pan=.09,v=.53,hall=.54)
    x.strings(39.92,'A1 E2 G3 Eb4',4.09,-27.21,v=.72,atk=.62,trem=True,expr=[.27,.62,.91,1.])
    x.drum(40.,-20.46,'heart',tun=.71)
    x.drum(41.47,-21.9,'throat',pan=.19)
    x.timp(40.,'A2',-24.1,roll=True,dur=1.671,shape=[.09,.37,.72,1.])
    x.mark(44.,'衔环撞击')
    x.note(44.,'bell','D2',7.8,-21.31,pan=.17,v=.86,hall=.54,void=.31)
    x.drum(44.,-17.68,'earth',tun=.776)
    x.gong(44.03,-26.62,'ff_hard',.71,-.26,d=2.66)
    x.sub(44.,'D1',3.64,-22.13,atk=.016,drift=.81)
    x.note(44.35,'tu','D2',1.98,-24.72,v=.82,pan=.11)
    x.note(46.08,'cb~','D2',5.61,-25.92,v=.74,pan=-.17)
    x.note(46.46,'va~','Eb4',4.96,-30.34,pan=.32,v=.53,expr=[.17,.98,.89,.63])
    x.drums(46.,[(0,-1,'slap'),(.69,-2,'slap'),(1.32,-2.4,'throat'),(2.,1.4,'war'),(3.,-2.1,'lo'),(4.,-1.61,'lo')],-21.86)
    x.timp(48.,'D3',-25.1,roll=True,dur=1.38,shape=[.69,.47,1.,.13])
    x.swell(50.87,3.1,-30.03,'cym',release=.13)
    # The last half second is just the mallet in air. Give the entire front to the drum head.
    invocation(x,52.,-15.34)
    x.gong(59.963,-31.46,'mp',.49,-.31,d=1.37,rev=True)
    # The portal.
    x.mark(60.,'双扉')
    x.crash(60.,-24.67,'fff_loose',.758,d=4.47)
    x.gong(60.,-23.69,'fff',.571,.32,d=6.18)
    x.drum(60.,-15.33,'giant',tun=.72)
    x.sub(60.,'D1',4.24,-20.71,level=1.,shape=[1.,.67,.71,.86],atk=.017)
    x.brass(60.,'D2 A2 D3 F3 A3 D4',3.88,-25.61,v=.91,accent=True)
    x.choir(60.,'D2 A2 F3 A3 D4',4.14,-27.2,syll='ma',n=8,v=.89,expr=[.69,1.,.91,.74])
    x.strings(59.9,'D2 A2 F3 A3 D4 F4 A4',4.21,-27.26,v=.88,atk=.126)
    x.drum(62.,-21.44,'throat',pan=.14)
    x.timp(63.,'A2',-20.7)
    for j,(b,root,base,top,voices) in enumerate([
     (64.,'Eb1','Eb2 Bb2 Eb3 G3','Eb2 Bb2 G3 Bb3 D4 G4','Eb2 Bb2 G3 Bb3 D4'),
     (68.,'Bb1','Bb1 F2 Bb2 D3','Bb1 F2 D3 A3 D4 F4','Bb2 D3 A3 D4 F4'),
     (72.,'A1','A1 E2 A2 E3','A1 E2 A2 D3 E4 Bb4','A2 E3 G3 D4 E4')]):
        x.sub(b,root,3.88,-22.97,atk=.107)
        x.brass(b,base,3.85,-26.51,v=.86,accent=True)
        x.strings(b-.09,top,4.14,-27.31,atk=.19,v=.76,trem=(j==2))
        x.choir(b,voices,4.08,-28.51,n=7,syll=('oa','aa','ao')[j],v=.91)
        x.drum(b,-18.33,'war' if j==1 else 'earth')
        for i,k in enumerate([0,1,2,1,0,2,1,3]):
            x.note(b+.5*i,'vc.',midi(base.split()[k])+12,.36,-25.21-(i%3),v=.81,pan=.27)
    x.horns(64.,[('Eb3',1.),('G3',1.),('D4',2.04),('F4',1.46),('D4',.57,-.8),('C4',.91,-1.1),('A3',1.,-.4),('Bb3',1.58),('A3',.46),('E3',1.39,-.5)],-23.5,v=.89)
    x.drums(64.,[(1.5,-5,'throat'),(2.,-1.4),(3.5,-5,'skin'),(5.,-4,'slap'),(6.,-1),(7.,-3.,'skin'),(7.5,-6.,'skin'),(9.,-3.31,'throat'),(10.,-1.94)],-20.21,'war')
    x.rattle(74.,1.85,-26.,-19.37,.253,'throat',tun=.91)
    x.swell(75.91,6.71,-26.1,'cym',release=.713)
    # Wing in profile. Pull back for one breath, then accelerate through the ravine.
    x.mark(76.,'破门')
    x.note(76.,'stone','A5',4.11,-27.8,v=.43,hall=.61,void=.6)
    x.note(76.02,'qin','D3',4.28,-25.87,touch=14.,hall=.52,void=.47)
    x.note(76.13,'vc','D3',3.66,-26.74,pan=.29,v=.36,atk=.21,expr=[.73,1.,.53,.19])
    x.roll(79.32,'zheng','D3 F3 A3 C4 D4 F4 A4 C5 D5 F5 G5 A5',.77,2.06,-26.41,pan=-.36,v=.68)
    x.drum(80.,-16.97,'earth')
    x.crash(80.,-27.94,'ff_tight',.901,d=1.72)
    for j,(b,root,fig,top) in enumerate([(80,'D1','D3 A3 C4 D4','D2 A2 F3 D4 A4'),(84,'C2','C3 G3 C4 E4','C2 G2 E3 D4 G4'),(88,'Bb1','Bb2 F3 A3 D4','Bb1 F2 D3 A3 D4'),(92,'A1','A2 E3 A3 D4','A1 E2 A2 D3 E4')]):
        x.sub(b,root,3.91,-23.42,atk=.057)
        x.strings(b-.113,top,4.17,-26.58,v=.77,atk=.131,expr=[.91,1.,.79,.93])
        if j>0:x.drum(b,-18.53-.6*j,'war')
        for i,k in enumerate([0,1,2,1,0,2,1,3]):
            p=midi(fig.split()[k])
            x.note(b+.5*i,'vc.',p,.39,-23.9-i%3,v=.76)
            x.note(b+.5*i,'va.',p+12,.324,-27.1-i%3,v=.71,pan=-.094)
            if j>1:x.note(b+.5*i+.25,'vn.',p+12,.239,-29.31-i%3,v=.73,pan=-.4)
            if i in (2,5,6):x.drum(b+.5*i,-22.3+i%2,'slap' if i==5 else 'throat',pan=.33*(-1)**j)
    x.line(80.,'vn',[('A4',1.41),('D5',1.72),('C5',.9,-.3),('G4',2.06),('C5',2.01),('D5',2.16),('F5',1.71,.72),('E5',1.141),('D5',1.86),('C5',.73,-.33)],-24.37,leg=True,v=.73,hall=.44)
    x.horns(88.,[('D4',1.56),('C4',.48,-1.),('A3',1.),('F3',1.,-1.66),('A3',3.67)],-23.94,v=.87)
    x.swell(95.96,7.72,-25.96,'cym',release=2.12)
    x.timp(91.,'A2',-20.94,dur=1.98,roll=True,shape=[.16,.37,1.])
    x.rattle(94.,1.91,-26.,-20.82,.25,'skin',tun=1.04)
