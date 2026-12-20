"""秋尝 · An empty place. A five-note scale with E natural added over the photograph."""
from stage import *
def play(x):
    # A window. Above the rain, one breath of metal, followed by a distant answer.
    x.mark(.86,'七月半，碗口泛音')
    x.note(.86,'bowl','D5',8.24,-38.6,pan=.23,v=.21,expr=[.65,1.,.74,.31],hall=.52,void=.53,far=.19)
    x.note(1.11,'vc','D3',6.82,-35.,pan=.07,atk=2.13,v=.18,hall=.56,void=.29,expr=[.55,.96,.85,.32])
    x.note(2.42,'vn','A4',4.69,-39.,pan=-.32,atk=1.56,v=.21,hall=.64,void=.34)
    x.note(3.28,'qin','A3',4.3,-27.5,pan=-.35,v=.24,touch=8,lp=5300,void=.26)
    x.sub(4.17,'D2',4.31,-34.,atk=1.31,shape=[.33,.96,.75,.19])
    x.mark(8.,'新米')
    # Attacks fall between the grains, leaving the last grain an open interval.
    x.roll(8.09,'qin','D3 A3',.168,3.62,-26.,v=.31,pan=-.24,lp=5700,void=.23)
    x.note(10.73,'hp','D4',3.65,-30.,v=.3,pan=.1,lp=4500,hall=.38)
    x.note(12.455,'stone','A5',3.42,-36.4,v=.24,pan=.18,lp=7800,hall=.59,void=.33)
    # The room opens. Almost a lullaby, two pitches first. The major third arrives at the letter.
    x.note(13.17,'pf','A4',2.04,-24.6,pan=.13,lp=3960,hall=.45,void=.25)
    x.note(14.,'pf','D5',3.05,-23.2,pan=.21,lp=3910,hall=.41,void=.24)
    x.note(14.06,'pf','D3',4.86,-25.6,pan=-.13,lp=3880,hall=.45)
    x.strings(13.87,'D2 A2 F3 E4 A4',6.2,-33.,expr=[.23,.86,.99,.68,.51],v=.18,atk=1.13,void=.19)
    x.note(16.9,'zheng','C5',2.22,-29.2,pan=-.42,touch=8.,v=.35,lp=6050,void=.22)
    x.note(17.53,'qin','A4',2.96,-27.4,pan=-.34,touch=17.,v=.42,void=.23)
    x.note(18.77,'vc','A3',1.15,-27.,pan=.21,atk=.182,v=.18,expr=[.48,1,.9,.61])
    x.mark(20,'信开了')
    # F/C. The inner voice passes through the four lines of the letter.
    x.strings(19.82,'C2 C3 F3 A3 G4',4.24,-31.7,v=.22,expr=[.38,.91,1.,.72],atk=.52)
    x.roll(19.84,'pf','C3 F3 A4',.17,3.73,-23.9,cres=2.6,pan=-.13,lp=4270,hall=.43,void=.11)
    x.note(20.06,'qin','D4',2.68,-27.4,bend=[(0.,0),(.24,0),(.38,165),(.49,198),(.91,197),(1.29,-4),(1.65,3)],v=.32,pan=-.28,lp=6820)
    x.note(22.07,'pf','G4',2.27,-25.4,pan=.14,lp=4600,void=.13)
    x.note(23.27,'pf','F4',2.14,-25.7,pan=.12,lp=4500,void=.15)
    x.strings(23.81,'Bb1 F2 Bb2 F3 D4',4.12,-31.,v=.28,expr=[.56,1.,.91,.8],atk=.61)
    x.roll(23.96,'zheng','Bb2 F3 C4 D4',.18,3.82,-24.7,cres=3.,v=.22,pan=-.38,hall=.43,void=.14,lp=6240)
    x.bamboo(24.34,[('F4',.58,0,{'slide':-81}),('G4',.99,1,{'leg':True}),('A4',1.01,2,{'leg':True}),('G4',.5,-1,{'leg':True,'fall':-53})],-26.3,tone='fl',pan=.16,air=-16.)
    # Returning-crane theme. A fragile anacrusis, with a finger slide entering D.
    x.mark(27.24,'纸鹤，二胡初陈')
    x.line(27.245,'hu',
        [('A4',.755,-1.82,dict(slide=(-69,.093),rel=.11,atk=.071,vib=12)),
         ('D5',2.28,.0,dict(leg=True,slide=(-177,.164),vib=23.4,expr=[.7,1.,.97,.82,.78],rel=.158)),
         ('C5',.72,-.76,dict(leg=True,vib=8.,slide=(42,.084))),
         ('A4',1.37,-1.38,dict(leg=True,slide=(61,.113),vib=21.5,fall=-8)),
         ('G4',.63,-2.14,dict(leg=True,vib=8,slide=(19,.051))),
         ('D4',2.64,-1.66,dict(slide=(112,.137),atk=.108,expr=[.74,.96,1.,.74,.37],vib=22,fall=-74,rel=.28))],
         -21.45,v=.47,pan=.062,hall=.44,void=.21,length=.999,lp=7030)
    x.strings(27.91,'G2 D3 Bb3 F4 A4',4.18,-30.5,expr=[.39,.84,1.,.67],v=.19,atk=.79,hall=.39,void=.06)
    x.roll(28.,'hp','G2 D3 G3 A3',.22,3.68,-28.7,lp=5370,hall=.46)
    x.note(29.64,'pf','Bb4',1.86,-31.,pan=-.13,lp=3910)
    x.note(30.98,'pf','G4',2.3,-29.3,pan=.17,lp=4710,hall=.53)
    x.strings(31.86,'D2 A2 C3 F3 A3',4.27,-30.4,expr=[.52,1.,.71,.52],v=.25,atk=.44,void=.14)
    x.note(32.,'pf','A3',3.97,-25.5,lp=4350)
    x.note(33.,'hp','F4',2.34,-29.1,pan=-.27,lp=5110)
    x.note(34.28,'pf','E4',2.71,-28.2,lp=4260,pan=.12,hall=.39)
    x.note(35.43,'pf','D4',2.45,-24.87,lp=4050,pan=-.08,void=.18)
    # The cinnabar spot. Break the home cadence with the two notes of the other shore.
    x.mark(36.,'朱砂')
    x.note(36.,'stone','D6',3.72,-31.2,v=.37,pan=.16,hall=.55,void=.49)
    x.note(36.05,'qin','A2',4.08,-24.8,v=.48,pan=-.22,touch=9.,hall=.41,void=.18)
    x.strings(35.89,'Bb1 F2 D3 A3 D4',3.91,-31.5,v=.31,expr=[.7,.96,1.,.74],atk=.59)
    x.bamboo(36.49,[('A4',.74,-2.1,dict(slide=-77)),('D5',1.48,0.,dict(leg=True,slide=-100)),('F5',.25,-2.,dict(leg=True)),('E5',.23,-1.3,dict(leg=True)),('D5',.84,-.8,dict(leg=True)),('C5',.76,-.85,dict(leg=True)),('A4',1.36,-2.1,dict(fall=-49))],-24.,tone='fl',air=-18.,pan=.15)
    x.strings(39.76,'C2 G2 E3 D4 G4',2.54,-31.2,atk=.47,leg=True,expr=[.64,.92,.94,1.])
    x.roll(40.68,'zheng','G3 A3 C4 D4 G4',.54,2.73,-30.8,pan=-.3,v=.37)
    # Pull out through the wall. Prelap of the city's mechanical pulse.
    x.mark(42.,'出窗')
    x.strings(41.89,'A1 E2 A2 D3 E4 A4',6.28,-28.6,v=.43,atk=.62,expr=[.41,.68,.86,1.,.82],hall=.44)
    x.sub(42.,'A1',5.86,-27.,atk=1.16,shape=[.31,.68,1.,.8])
    x.bow(42,'vc',[(0,'D3',1.86),(1.94,'C3',1.12,-2),(3.,'A2',2.62,-.6)],-25.8,v=.32,atk=.169)
    x.note(44.1,'vn','E5',3.98,-31.2,v=.41,atk=.67,expr=[.17,.46,1.,.95])
    x.swell(47.93,4.78,-33.,pan=.31,release=1.59)
    for b in (44.,45.5,46.,47.,47.5):
        x.drum(b,-33+(b-44.)*1.7,'lo',pan=-.2,tun=.76)
    x.roll(47.32,'hp','A2 E3 A3 C4 E4 G4 A4 C5 E5',.574,2.32,-29.6,cres=3.,void=.135)
