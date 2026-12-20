"""万家. The 144 pulse opens onto 96. Brass, high double reed, and a reprise of the theme of Earth.
After the train there remains only a little sound on the surface of the river."""
from pageant import *
from music_h import EARTH
def water(x):
    x.mark(0.,'眼中金日')
    # The camera inside the pearl. Suspended A from J goes down, first, to B minor.
    x.sub(0.,'B1',4.37,-22.69,atk=.074,rel=.34,shape=[.96,.87,.71,.34])
    x.drum(0.,-16.67,'earth',tun=.91)
    x.gong(0.,-26.07,'ff',.637,d=4.21,hall=.54,void=.31)
    x.crash(0.,-26.84,'ff_loose',.97,d=2.43)
    x.strings(-.161,'B1 F#2 D3 A3 D4 F#4 B4',4.54,-27.36,v=.83,atk=.249,rel=.43,expr=[.97,.81,.68,.31])
    x.choir(-.093,'B2 F#3 B3 D4 F#4 A4',4.39,-28.27,syll='aa',n=9,v=.84,hall=.61,void=.36,expr=[.94,1.,.91,.76,.27])
    x.brass(.0,'B1 F#2 B2 D3',2.17,-26.16,v=.87,accent=True,expr=[1.,.79,.37])
    x.horns(.0,[('F#4',1.21),('E4',.76,-.96),('B3',1.83,-.81)],-23.37,v=.87)
    x.line(-.03,'vn',[('F#5',1.96),('B5',.94,.16),('A5',.53,-.71),('F#5',.84,-1.26)],-25.46,v=.78,leg=True,pan=-.38,expr=[.93,1.,.81,.64])
    x.note(2.,'bell','B3',4.27,-29.91,pan=.37,v=.74,hall=.517,void=.26)
    x.drum(2.,-20.41,'throat',tun=.87)
    x.timp(2.,'B2',-22.89,pan=-.31)
    x.bow(2.03,'hp',[(.0,'B5',1.63),(.3,'A5',1.53),(.57,'F#5',1.43),(.83,'E5',1.43),(1.09,'B4',1.41),(1.34,'A4',1.41),(1.56,'F#4',1.21),(1.79,'D4',1.13),(1.99,'B3',1.13),(2.16,'F#3',.917),(2.34,'B2',.91)],-26.61,pan=-.41,hall=.46)
    x.swell(5.29,3.61,-29.08,'gong',release=.091)
    x.note(4.5,'qin','B2',1.06,-24.89,bend=-57,pan=.24,v=.83,lp=5900,hall=.37,void=.23)
    x.mark(5.5,'入江')
    x.drum(5.5,-14.68,'giant',tun=.83,hall=.37,void=.18)
    x.timp(5.506,'G2',-20.88,dt=.013)
    x.gong(5.5,-25.06,'ff_hard',.596,d=4.31,pan=-.31)
    x.crash(5.51,-24.61,'fff_loose_2',.84,d=4.11)
    x.sub(5.5,'G1',4.47,-20.86,atk=.017,shape=[1.,.81,.71,.56],level=1.26,drift=1.49)
    x.brass(5.5,'G2 D3 G3 B3',3.224,-24.41,accent=True,v=.94,expr=[.89,1.,.97,.79])
    x.choir(5.5,'G2 D3 B3 D4 A4 B4',4.46,-28.39,v=.91,syll='oa',n=9,expr=[.97,.91,.86,1.,.81])
    x.strings(5.46,'G2 D3 G3 B3 D4 G4 A4',4.57,-26.84,atk=.114,v=.84)
    x.line(5.53,'vn',[('B5',1.49,.33),('A5',.667,-.97),('G5',.82),('F#5',1.16,-.83)],-24.74,v=.87,leg=True,pan=-.39)
    x.horns(5.53,[('B3',1.49,.33),('D4',.667,-.97),('G4',.82),('F#4',1.33,-.81)],-23.21,v=.91)
    for j in range(3):
        x.roll(5.71+j*1.39,'zheng' if j%2 else 'hp','G3 B3 D4 E4 G4 A4 B4 D5 E5 G5 A5',1.03+j*.013,1.96,-27.94,pan=.37*(-1)**j,hall=.43,void=.16)
    x.drums(5.5,[(1.5,.71,'war'),(2.167,-2.31,'throat'),(3.,.17,'earth'),(4.25,-3.06,'slap')],-18.91)
    x.mark(10.,'沿浪')
    x.sub(9.98,'A1',5.71,-23.47,atk=.18,shape=[.77,.46,.41,.61,.97])
    x.strings(9.87,'A2 E3 A3 D4 E4',6.09,-28.76,atk=.27,v=.67,expr=[.81,.73,.51,.69,1.06])
    x.drum(10.,-18.83,'floor')
    x.note(10.061,'qin','A3',1.74,-25.07,bend=-141,pan=-.19,hall=.53)
    x.note(11.33,'zheng','E4',2.31,-26.73,v=.69,pan=.24,bend=126)
    x.note(12.,'pf','D5',3.43,-24.31,pan=.081,hall=.53,void=.27,v=.47)
    x.note(12.61,'cup','A5',3.11,-30.41,v=.43,pan=.23,hall=.49,void=.19)
    x.note(12.61,'hp','A4',2.31,-27.24,v=.61,pan=-.36)
    x.strings(13.31,'A2 E3 G3 C#4 A4',2.634,-28.76,trem=True,v=.89,expr=[.21,.69,1.21])
    x.brass(13.51,'A2 E3 A3',2.31,-26.19,v=.84,expr=[.33,.71,.94,1.])
    x.drum(13.51,-19.71,'war')
    x.rattle(14.,1.81,-28.61,-18.98,step=.167,typ='skin',pan=.47)
    x.timp(13.41,'A2',-23.11,roll=True,dur=1.51,shape=[.16,.39,.79,1.26])
    x.swell(15.857,3.388,-26.13,'cym',release=.87)
def earth(x):
    x.mark(16.,'神临大江')
    # Hold the initial third back until the face clears the dragon. A new attack every two beats.
    for j,(b,d,root,ch,br,voices) in enumerate([
        (16.,4.,'D1','D2 A2 D3 A3 D4 E4 A4','D2 A2 D3 A3','D2 A2 D3 A3 D4 A4'),
        (20.,2.,'G1','G2 D3 G3 B3 D4 A4','G2 D3 G3 B3','G2 D3 G3 B3 D4 G4'),
        (22.,2.,'F#1','F#2 A2 D3 A3 D4 F#4','F#2 A2 D3','F#2 D3 A3 D4 F#4'),
        (24.,2.,'E1','E2 B2 E3 G3 B3 D4 G4','E2 B2 G3','E2 B2 E3 G3 D4 G4'),
        (26.,2.,'G1','G2 D3 G3 B3 D4 A4','G2 D3 B3','G2 G3 B3 D4 G4'),
        (28.,2.,'A1','A1 E2 A2 G3 D4 E4','A2 E3 A3','A2 E3 A3 D4 E4')]):
        x.sub(b,root,d-.03,-22.03-.847*(j>1),atk=.059,rel=.24,level=1.11)
        x.strings(b-.129,ch,d+.24,-26.94,v=.87,atk=.21,hall=.44,expr=[.87,1.,.89,.81])
        x.brass(b,br,d*.931,-26.19-j*.16,v=.9,accent=j<3,expr=[.94,.91,.79,.67])
        x.choir(b-.06,voices,d+.14,-28.27-.19*j,n=9,v=.91,syll=['aa','oa','ao','ou','aa','oa'][j],expr=[.81,.96,1.,.81])
    x.drum(16.,-14.97,'giant',tun=.861)
    x.crash(16.,-25.27,'fff_loose',.893,d=4.74)
    x.gong(16.,-25.84,'ff',.677,d=5.377,hall=.61,void=.29)
    x.note(16.,'bell','D3',10.7,-27.74,v=.71,pan=.21,hall=.52,void=.27)
    x.note(16.,'bell','A4',7.71,-31.31,v=.61,pan=-.34,hall=.54,void=.33)
    x.timp(16.,'D2',-21.16,dt=.017)
    x.drum(18.,-17.41,'earth')
    x.timp(18.,'D3',-22.71)
    x.roll(18.431,'hp','D3 A3 D4 E4 F#4 A4 B4 D5 E5 F#5 A5',1.54,2.19,-25.77,v=.83,pan=-.41)
    x.swell(19.936,2.77,-28.57,'cym',release=1.91)
    x.mark(20.,'金冠出云')
    x.drum(20.,-15.54,'giant',tun=.817,hall=.46,void=.16)
    x.crash(20.,-25.91,'ff_loose',.743,pan=-.27,d=4.19)
    x.note(20.,'bell','G3',6.63,-26.79,v=.81,pan=-.27,hall=.63,void=.334)
    # Theme is stated in full for the first time by horns and trumpet with the violin line a register higher.
    x.horns(16.,EARTH,-23.09,crown=-8.03,v=.89)
    x.line(15.98,'vn',EARTH,-24.87,trans=12,v=.84,leg=True,pan=-.31,hall=.49,void=.18)
    x.line(15.97,'vc',EARTH,-25.1,trans=-12,v=.84,leg=True,pan=.29,hall=.44)
    x.note(17.47,'va','F#4',2.44,-26.47,v=.83,pan=.11,hall=.46)
    x.strings(17.89,'F#3 A3 F#4',2.19,-28.64,v=.77,atk=.31)
    x.drums(20.,[(1.,-2.46,'throat'),(1.5,-2.91,'slap'),(2.,.71,'earth'),(3.,-2.1,'skin'),(3.51,-1.77,'slap'),(4.,.94,'war'),(5.,-1.21,'throat'),(6.03,.69,'earth'),(7.,-2.6,'skin'),(8.,.94,'earth'),(9.17,-.74,'war')],-18.69)
    x.mark(24.,'万家明灯')
    x.horns(24.,[('G4',1.46),('F#4',.61,-.71),('D4',1.28,-.24),('E4',.68),('A3',1.54,-1.06)],-23.67,v=.86)
    reed(x,24.047,[('G5',1.51,-.11,-127),('F#5',.49,-1.1),('D5',1.03,-.71,41),('B4',.51,-1.36),('A4',.49,-1.17,-51),('B4',.7,-.71,-94),('C#5',.26,-.91),('E5',.91,.0,-97,-61)],-26.43,pan=.21,hall=.54)
    # The windows of one building start a run that lights the entire neighbourhood.
    for j,b in enumerate([24.,25.,26.031,27.,28.,29.17]):
        n='E4 G4 B4 D5 E5 A5'.split()[j]
        x.note(b,'stone',n,2.31,-30.43,pan=-.41+j*.147,hall=.53,void=.17)
        x.roll(b,'zheng',['E3 G3 B3 D4','G3 B3 D4 E4','B3 D4 G4 A4','D4 G4 A4 B4','E4 A4 B4 D5','A4 C#5 E5 A5'][j],.341,1.373,-28.27,v=.81,pan=-.311+j*.146,hall=.41)
    x.roll(25.64,'hp','G3 A3 B3 D4 E4 G4 A4 B4 D5 E5 G5 A5',1.37,1.99,-26.89,v=.73)
    x.rattle(28.47,1.51,-27.41,-21.41,step=.166667,typ='skin',pan=.43)
    x.swell(29.91,3.07,-27.56,'cym',release=.74)
def lastflight(x):
    x.mark(30.,'飞离掌心')
    # Flight set in groups of five and five, then quarter notes, then half of the earlier train rhythm.
    for j,(b,d,root,ch,grid) in enumerate([
      (30.,3.33,'D1','D2 A2 F#3 A3 D4 F#4 A4','D3 A3 D4 E4 F#4 A4'),
      (33.33,1.67,'B1','B1 F#2 D3 A3 D4 F#4','B2 F#3 A3 D4 F#4 A4'),
      (35.,1.,'G1','G2 D3 G3 B3 D4 G4','G2 D3 G3 B3 D4 G4'),
      (36.,2.,'A1','A1 E2 A2 G3 D4 E4','A2 E3 A3 D4 E4 A4'),
      (38.,2.,'D1','D2 A2 F#3 A3 D4 E4','D3 F#3 A3 D4 E4 F#4'),
      (40.,2.5,'G1','G2 D3 G3 B3 D4 A4','G2 D3 G3 B3 D4 G4'),
      (42.5,1.1,'A1','A1 E2 A2 G3 D4 E4','A2 E3 A3 D4 E4 A4')]):
        x.sub(b,root,d-.01,-23.31,atk=.049,rel=.177)
        x.strings(b-.091,ch,d+.173,-27.13,v=.83,atk=.14,rel=.24)
        if j<4:x.choir(b,'D3 A3 D4 F#4 A4' if j==0 else ch.split()[2:],d+.09,-29.91,n=7,v=.76,syll='ua')
        arps=grid.split()
        for i in range(round(d*6)):
            k=midi(arps[[0,1,2,3,5,4,3,2,1,2,4,5][i%12]])
            x.note(b+i/6,'pi' if i%2 else 'zheng',k+12 if i%3==0 else k,.69,-28.73-.56*(i%3),pan=.39*(-1)**i,v=.717,lp=8410)
            if i%2==0:x.note(b+i/6,'vc.',k if k<56 else k-12,.31,-25.91,pan=.28,v=.79,rel=.093)
    x.drum(30.,-15.37,'giant')
    x.crash(30.,-25.89,'ff_loose',.873,d=3.27)
    x.note(30.,'bell','D4',5.47,-28.91,pan=-.24,hall=.51,void=.271)
    # The grandmother's phrase drops its minor third.
    tune=[('A4',.91,-.81,dict(slide=-96)),('D5',1.83,.56,dict(leg=True,slide=-176)),('B4',.64,-.79,dict(leg=True)),('A4',1.09,-.21,dict(leg=True)),('G4',.61,-.64,dict(leg=True)),('B4',.92,-.36,dict(leg=True,slide=-79)),('A4',1.13,-.43,dict(leg=True)),('E5',.41,-.44,dict(leg=True,slide=-131)),('D5',1.26,.21,dict(leg=True,slide=19))]
    x.line(30.,'hu',tune,-22.31,pan=.023,v=.674,lp=7640,hall=.41,void=.17,length=.994)
    x.line(30.,'vn',tune,-26.03,trans=12,v=.77,leg=True,pan=-.39,hall=.47)
    x.horns(30.,[('F#4',1.69),('E4',1.64,-.91),('D4',1.67,-.37),('B3',.94,-.67),('A3',1.91,-.83)],-24.61,v=.81)
    x.drums(30.,[(.83,-3.16,'skin'),(1.67,.41,'war'),(2.47,-2.16,'throat'),(3.33,.31,'earth'),(4.18,-3.21,'slap'),(5.,.57,'earth'),(6.,.47,'war'),(6.5,-3.63,'skin'),(7.01,-1.91,'throat'),(7.73,-1.81,'slap'),(8.,1.13,'giant'),(9.,-1.63,'throat'),(9.71,-2.91,'skin'),(10.,.91,'war'),(11.,.37,'earth'),(11.5,-2.71,'slap'),(12.5,.91,'war'),(13.51,1.16,'earth')],-18.97)
    x.mark(38.,'再过人间')
    x.brass(38.,'D2 A2 D3 F#3',1.81,-25.91,accent=True,v=.87)
    x.brass(40.,'G2 D3 G3 B3',1.71,-25.81,accent=True,v=.89)
    x.brass(42.5,'A2 E3 A3',.73,-25.61,accent=True,v=.88,rel=.106)
    x.timp(41.31,'A2',-22.57,roll=True,dur=1.21,shape=[.21,.61,1.])
    x.swell(43.441,3.39,-27.47,'cym',release=.114)
    x.mark(44.,'风止')
    # No downbeat after the last hammer. Over the water a single note stirs, then another answers.
    x.note(46.73,'pf','A4',4.66,-30.66,v=.24,pan=-.17,hall=.61,void=.33,lp=3410)
    x.note(49.66,'pf','D5',5.41,-27.19,v=.29,pan=.22,hall=.53,void=.27,lp=3760)
    x.note(49.72,'stone','A5',3.67,-37.19,v=.233,pan=.29,hall=.74,void=.38)
    x.note(50.39,'vn','A4',4.36,-38.27,pan=-.31,v=.16,atk=1.037,expr=[.23,.78,1.,.39],hall=.69,void=.39)
    x.note(51.87,'pf','C5',2.9,-29.77,v=.23,pan=.13,hall=.49,void=.26,lp=3920)
    x.note(52.81,'pf','A4',3.61,-29.06,v=.23,pan=-.16,hall=.53,void=.26,lp=3840)
    x.mark(54.31,'相触')
    x.note(54.31,'qin','D4',4.913,-28.69,v=.31,harm=2,touch=6,pan=-.07,hall=.49,void=.33,swing=.0)
    x.note(54.31,'cup','D6',4.31,-36.51,v=.26,pan=.14,hall=.53,void=.34,swing=.0)
    x.note(54.312,'pf','G4',3.81,-27.89,pan=.037,v=.29,hall=.51,void=.24,lp=3730)
    x.note(55.677,'pf','D4',5.18,-26.17,pan=-.16,v=.33,hall=.53,void=.18,lp=3840)
    x.strings(54.81,'G2 D3 G3 B3 D4',3.49,-33.19,atk=1.01,v=.24,expr=[.19,.71,1.,.84])
    x.strings(57.83,'A2 E3 G3 D4',3.34,-31.74,atk=.631,v=.28,expr=[.63,.93,.87,.74])
    x.strings(60.9,'A2 E3 A3 C#4',3.37,-30.79,atk=.513,v=.34,expr=[.41,.81,.91,.93])
    x.note(57.93,'hp','G4',3.03,-28.86,v=.53,pan=-.31)
    x.note(58.076,'pf','A3',3.94,-26.61,pan=.11,v=.36,hall=.47,void=.11,lp=4310)
    x.note(59.13,'pf','E4',3.01,-28.37,pan=-.14,v=.33,hall=.47,lp=4230)
    x.note(60.71,'pf','D5',3.33,-27.91,pan=.18,v=.37,hall=.41,lp=4270)
    x.line(58.416,'vc',[('G3',1.06,-.81),('A3',1.99,.21,dict(leg=True)),('B3',1.38,.07,dict(leg=True)),('C#4',1.19,-.77,dict(leg=True))],-25.37,v=.43,pan=.21,hall=.37,leg=True)
    x.roll(62.01,'hp','A3 C#4 E4 A4 B4 E5 A5',1.86,2.76,-29.89,pan=-.39,hall=.46)
def play(x):
    water(x);earth(x);lastflight(x)
