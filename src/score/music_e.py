"""酆都. The ferryman is the pivot between the two monumental parts of the city."""
from stage import *

def play(x):
    x.mark(0.,'酆都全境')
    # Three four-beat terraces. The camera crests on a second trumpeting line rising from the low horns.
    for j,(b,root,ch,br,v) in enumerate([
      (0,'D1','D2 A2 D3 F3 A3 D4 F4 A4','D2 A2 D3 F3 A3','D3 A3 D4 F4 A4'),
      (4,'Bb1','Bb1 F2 Bb2 D3 F3 A3 D4 F4','Bb1 F2 Bb2 D3 F3','Bb2 F3 A3 D4 F4'),
      (8,'G1','G2 D3 G3 Bb3 D4 A4','G2 D3 G3 Bb3','G2 D3 G3 Bb3 D4')]):
        x.sub(b,root,3.97,-21.83 if j==0 else -23.64,atk=.032,shape=[.96,.76,.74,.94])
        x.strings(b-.124,ch,4.173,-27.26-j*.21,atk=.243,v=.79,hall=.41,expr=[.93,1.,.86,.76] if j==0 else [.71,.96,1.,.84])
        x.brass(b,br,3.89,-26.08-j*.29,v=.81,accent=j==0,expr=[.94,.89,.76,.62])
        x.choir(b-.11,v,4.17,-27.79-.42*j,syll=['oa','aa','ao'][j],v=.86,n=9,hall=.58,void=.33,expr=[.91,1.,.93,.73])
        if j==0:
            x.drum(b,-15.68,'giant',tun=.83)
            x.crash(b,-24.89,'fff_loose',.91,d=6.92)
            x.gong(b,-24.95,'ff',.67,d=6.7)
            x.note(b,'bell','D3',12.1,-30.33,pan=-.38,v=.73,void=.28)
        else:
            x.drum(b,-18.6-j*.67,'earth',tun=1.01-.048*j)
            x.timp(b,'F2' if j==1 else 'G2',-23.,dt=.017)
    town=[('D4',2.84,.11),('A3',1.16,-1.37),('F4',1.44,.68),('E4',.58,-.93),('D4',1.96,.16),('Bb3',1.26,-.98),('A3',.73,-1.),('G3',1.93,-1.7)]
    x.horns(.01,town,-23.32,v=.89)
    x.line(-.038,'vn',town,-25.64,trans=12,v=.73,leg=True,hall=.47,void=.19,pan=-.28)
    x.line(1.02,'tp',[('A4',2.88,-.81),('D5',2.51,.32),('C5',.44,-1.),('A4',1.17,-.8),('G4',2.,-1.2),('D4',1.96,-1.7)],-29.11,v=.71,atk=.17,hall=.55,void=.22)
    x.timp(2.94,'A2',-23.58,pan=.21)
    x.note(3.61,'zheng','A4',2.1,-30.1,pan=.37,touch=14.)
    x.roll(7.31,'hp','F3 A3 Bb3 D4 F4 A4 C5 D5 F5 A5',.78,2.87,-25.79,hall=.47)
    x.swell(10.17,4.03,-31.1,'cym',release=1.8)
    x.note(10.04,'vc','D3',2.09,-24.99,v=.58,pan=.24)
    # Roofline. Fast tremolo falls away toward the hull.
    x.strings(11.92,'A1 E2 A2 C3 G3 D4',6.28,-29.76,atk=.37,v=.54,expr=[1.,.84,.62,.41])
    x.drum(12.,-20.02,'throat',tun=.86)
    x.drum(12.01,-21.5,'lo',pan=-.13)
    x.sub(12.,'A1',4.1,-26.,shape=[1.,.68,.4,.11])
    for k,p in enumerate('A5 G5 E5 D5 C5 A4 G4 E4 D4'.split()):
        x.note(11.811+k*.104,'pi',p,.94,-29.8+.24*k,v=.57,pan=.47-.105*k,hall=.42,void=.22,lp=8540)
    for k,p in enumerate('C4 D4 E4 G4 A4 C5 A4 G4 E4 D4 C4 A3'.split()):
        x.note(12.99+k*.326,'hp',p,1.47,-27.43-k*.36,pan=-.52+.071*k,hall=.42,void=.23)
    x.note(13.65,'vn~','A4',3.93,-31.41,v=.3,pan=-.44,atk=.27,expr=[.61,1.,.72,.38],void=.22)
    x.note(16.05,'wind','D6',2.89,-35.23,pan=.49,v=.41,hall=.52,void=.36)
    x.mark(18.,'有船来')
    # A low wooden response to the bow of the boat. Leave room around every pull of the oar.
    for k,(b,key) in enumerate([(18.,'D3'),(19.9467,'A3'),(22.48,'C4'),(24.2373,'D4'),(26.86,'F3'),(28.2747,'G3'),(31.21,'A3'),(32.0747,'D4')]):
        x.note(b,'qin',key,3.37,-25.03-k%3*1.24,pan=-.24+.049*k,v=.34,touch=9.,hall=.44,void=.27,bend=[(0.,0),(.48,0),(.71,-42),(.97,7)] if k in (0,5) else 0.)
        if k%2==1:x.drum(b,-33.71,'hand',pan=-.39,tun=.56,hall=.36)
    x.strings(17.84,'D2 A2 C3 F3',6.39,-32.1,atk=.92,v=.34,expr=[.23,.84,1.,.73],void=.17)
    x.note(18.34,'bs','D3',3.78,-28.7,pan=.126,v=.21,expr=[.39,.92,1.,.58],atk=.36)
    x.note(21.39,'vc','A3',2.61,-28.04,v=.33,pan=.41,atk=.44,expr=[.21,.91,1.,.86])
    x.strings(23.98,'Bb1 F2 D3 A3',4.18,-32.26,v=.23,atk=.78)
    x.strings(28.01,'G2 D3 G3 Bb3',4.11,-31.73,v=.28,atk=.66)
    x.mark(24.,'冥河摆渡')
    # A breath-shaped tune. The oboe enters only in the ferryman's close-up.
    ferry=[('D4',1.31,0.,dict(slide=-83,vib=16.)),('F4',.29,-1.8,dict(leg=True,vib=4)),('G4',.4,-1.4,dict(leg=True,vib=4)),('A4',1.43,.44,dict(leg=True,slide=-47,vib=16.)),('G4',.57,-1.21,dict(leg=True,vib=7)),('F4',1.26,-.87,dict(leg=True)),('D4',1.03,-1.1,dict(leg=True,fall=-34)),(None,.46),('C4',.92,-2.21,dict(slide=-54)),('D4',2.01,-.31,dict(leg=True,slide=-41,vib=16.))]
    x.line(23.22,'ob',ferry,-25.21,v=.29,pan=.106,hall=.48,void=.23,lp=6340)
    x.bamboo(25.05,[('A4',1.77,-1.5),('G4',.58,-2.8,dict(leg=True)),('F4',1.16,-2.2,dict(leg=True)),('D4',1.67,-2.9,dict(fall=-57))],-30.2,tone='fl',air=-13.4,pan=-.18,void=.39)
    x.note(27.24,'hp','D5',2.05,-31.4,hall=.51,void=.16)
    # The light on the prow says 'peace'. Two unadorned notes recall the photograph.
    x.mark(32.,'平安')
    x.roll(31.94,'pf','D3 A3 D4',.17,4.4,-26.8,lp=3920,pan=-.08,hall=.52,void=.23)
    x.note(32.16,'stone','A5',4.,-35.4,pan=.17,v=.28,void=.34)
    x.strings(31.89,'D2 A2 C3 F3 A3',6.42,-31.28,v=.24,atk=.68,hall=.46,void=.17)
    x.line(32.41,'hu',[('A4',.68,-1.63,dict(slide=-63)),('D5',1.46,.1,dict(leg=True,slide=(-173,.139),vib=21)),('C5',.63,-1.1,dict(leg=True)),('A4',1.41,-1.84,dict(leg=True)),('G4',1.5,-2.81,dict(leg=True,fall=-62))],-24.3,hall=.52,void=.29,lp=6760)
    x.gong(37.92,-33.21,'mp',.54,pan=.37,d=1.88,rev=True)
    x.mark(38.,'奈何桥')
    x.sub(38.,'G1',5.94,-24.32,atk=.24)
    x.strings(37.82,'G2 D3 F3 A3 Bb3 D4',6.26,-28.72,atk=.41,expr=[.51,1.,.91,.67])
    x.drum(38.,-18.51,'earth',tun=.83)
    x.brass(38.,'G2 D3 G3',2.7,-27.63,v=.67,expr=[.71,1.,.79,.43])
    x.choir(37.83,'G2 D3 G3 Bb3',5.9,-30.4,n=8,v=.61,syll='mo',expr=[.43,.92,1.,.74])
    x.drum(40.98,-22.99,'lo',pan=.24,tun=.71)
    x.note(41.56,'vc','A3',2.52,-26.52,pan=.18,v=.53,expr=[.38,.87,1.,.89])
    x.strings(43.91,'A1 E2 A2 G3 D4',5.97,-29.83,atk=.41,expr=[.81,.94,.78,.47])
    x.choir(44.,'A2 E3 G3 D4',5.83,-30.73,n=7,v=.49,syll='ou',expr=[.75,.89,.76,.41])
    x.gong(44.,-30.28,'mp_hard',.63,pan=-.27,d=4.51)
    for i in range(6):
        x.drum(44.+i,-25.6-i*.94,'lo' if i%2==0 else 'hand',pan=.22*(-1)**i,tun=.76)
        if i in (0,2,4):x.note(44.+i,'vcp',['A2','E3','G3'][i//2],.91,-26.72-i*.4,pan=.34,hall=.51,void=.28)
    # All other instruments hold for three strokes from one heavy bell. The clapper repeats.
    x.note(49.91,'vn~','D5',5.96,-37.2,pan=-.2,v=.21,atk=.61,expr=[.27,.54,.91,1.38],hall=.73,void=.32)
    for j,b in enumerate((51.,53.,55.)):
        gain=[-27.1,-26.4,-23.81][j]
        x.mark(b,'檐铃 '+str(j+1))
        x.note(b,'bell','D4',6.21,gain,v=.43+.146*j,pan=.06-j*.11,hall=.57,void=.34)
        x.note(b,'wind','A5',2.91,gain-5.7,v=.53,pan=.22-.146*j,hall=.49,void=.31)
        x.note(b,'stone','D6',2.19,gain-10.4,v=.38,pan=.13,dt=.013)
    x.swell(56.,3.07,-28.26,'cym',release=1.19)
    x.roll(55.31,'hp','D3 F3 G3 A3 C4 D4 F4 A4 C5 D5 A5',.716,1.61,-26.74)
    x.mark(56.,'十殿长阶')
    x.drum(56.,-16.6,'giant')
    x.crash(56.,-26.41,'ff_tight',.91,d=2.48)
    x.sub(56.,'D1',4.07,-22.36,atk=.063)
    x.strings(55.9,'D2 A2 F3 D4 E4 A4',4.12,-26.3,atk=.213,v=.87,expr=[1.,.78,.71,.96])
    x.choir(56.,'D3 F3 A3 D4',3.86,-29.37,v=.87,n=8,syll='oa')
    x.horns(56.,[('D4',1.54),('A3',.49,-1.01),('F4',.98,.33),('E4',.96,-.72),('D4',.86),('C4',.45,-.71),('A3',.67,-1.13),('Bb3',.75,-1.47),('A3',1.08)],-23.17,v=.91)
    x.strings(59.86,'Eb2 Bb2 G3 D4 G4',2.27,-26.43,atk=.143,v=.86)
    x.strings(61.89,'A1 E2 A2 E3 G3 Bb4',2.26,-26.73,atk=.111,v=.84)
    x.brass(60.,'Eb2 Bb2 G3',1.94,-25.7,accent=True)
    x.brass(62.,'A2 E3 A3',1.76,-25.37,accent=True)
    for k in range(24):
        idx=k%6
        seq=['D3 A3 F3 D4 C4 A3','F3 A3 D4 F4 E4 D4','Eb3 Bb3 D4 Eb4 D4 Bb3','A2 E3 A3 D4 E4 A3'][k//6].split()
        x.note(56.+k/3,'vc.',seq[idx],.313,-24.66-1.19*(k%3),pan=.31,rel=.087)
        x.note(56.+k/3,'va.',midi(seq[idx])+12,.291,-27.17-.93*(k%3),pan=-.22,rel=.084)
        if k%3==0:x.drum(56.+k/3,-22.94+k*.087,'throat' if k%2 else 'slap',pan=.29*(-1)**k)
    x.rattle(62.,1.97,-27.63,-19.71,step=1/6,typ='skin',pan=.44,tun=.89)
    x.swell(64.,4.04,-26.54,'gong',release=2.76)
