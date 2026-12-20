"""望乡. Almost no percussion. One pianist, the bow of an erhu, then the first major third."""
from stage import *

def play(x):
    x.mark(0.,'望乡台')
    # The camera catches up with the last paper wing. The bottom of the mirror resonates in D.
    x.note(.816,'bowl','D4',9.,-39.71,v=.24,pan=.21,hall=.73,void=.49,far=.41)
    x.note(.07,'cb','D2',7.84,-36.14,v=.21,atk=2.03,expr=[.31,.81,1.,.51],pan=.21,lp=962,hall=.6,void=.28)
    x.note(1.77,'vn','A4',6.24,-38.96,v=.21,atk=1.56,hall=.67,void=.41,pan=-.47)
    x.note(2.48,'pf','A4',3.91,-28.53,hall=.71,void=.39,pan=-.17,lp=3760,far=.064)
    x.note(3.51,'pf','D5',4.61,-27.18,hall=.71,void=.41,pan=.22,lp=3860,far=.09)
    x.note(5.89,'pf','C5',3.42,-30.11,hall=.64,void=.34,pan=.13,lp=3940)
    x.note(6.68,'pf','A4',3.69,-28.51,hall=.61,void=.34,pan=-.07,lp=4130)
    x.mark(8.,'婆婆')
    x.note(7.96,'pf','G4',3.4,-26.41,hall=.53,void=.33,pan=.04,lp=3810)
    x.note(7.97,'pf','Bb2',5.39,-27.16,hall=.51,void=.23,pan=-.18,lp=3190)
    x.note(9.46,'pf','D4',3.01,-26.33,hall=.51,void=.28,pan=-.09,lp=3780)
    x.strings(7.72,'Bb2 F3 A3 D4',4.31,-33.83,v=.23,atk=1.06,hall=.41,void=.24,expr=[.34,.72,1.,.81])
    x.strings(11.79,'G2 D3 F3 A3',4.31,-33.14,v=.22,atk=.81,hall=.48,void=.16)
    # A lower version of the melody from the first reel is left unfinished.
    x.line(9.43,'vc',[('F3',1.62,-1.,dict(atk=.328,expr=[.51,1.,.82,.71])),('G3',.94,-1.84,dict(leg=True)),('A3',1.64,-.1,dict(leg=True,expr=[.81,1.,.81,.6])),('G3',.48,-1.2,dict(leg=True)),('D3',1.91,-1.06,dict(leg=True,expr=[.76,1.,.62,.38]))],-26.18,v=.28,pan=.21,hall=.43,void=.13)
    x.note(11.74,'hp','D4',2.7,-30.,pan=-.38,hall=.57,void=.26)
    x.note(12.12,'pf','G3',3.81,-27.38,pan=-.07,lp=3620,hall=.47)
    x.note(13.48,'qin','F4',2.69,-30.1,pan=-.31,v=.27,harm=2,touch=4,lp=6320,hall=.41,void=.24)
    x.mark(14.61,'花簪')
    x.note(14.61,'stone','A5',4.31,-35.91,v=.21,pan=-.31,hall=.69,void=.39)
    x.note(15.34,'pf','A4',2.71,-27.26,pan=.13,lp=4110,hall=.52,void=.26)
    # The reflection is lit from the other side. The piano comes forward and the room gets smaller.
    x.mark(16.14,'照见家')
    x.strings(15.81,'F2 C3 A3 D4 G4',4.41,-32.64,v=.26,atk=.761,hall=.37,expr=[.38,.81,1.,.66])
    x.roll(15.89,'pf','F3 C4 A4',.221,3.61,-25.47,cres=2.36,pan=-.11,lp=4870,hall=.36,void=.11)
    x.note(17.71,'pf','C5',2.83,-26.18,pan=.17,lp=4510,hall=.38,void=.11)
    x.note(18.97,'hp','G4',1.96,-30.13,pan=.31,hall=.41)
    x.strings(19.88,'C2 G2 E3 G3 D4',3.31,-30.66,atk=.59,v=.31,expr=[.58,.91,1.,.71])
    x.strings(23.04,'Bb1 F2 D3 A3 D4',3.31,-30.18,v=.34,atk=.52,expr=[.41,.87,1.,.74])
    x.strings(26.09,'D2 A2 C3 F3 A3',3.92,-31.48,v=.25,atk=.41,expr=[.63,1.,.71,.31])
    x.note(20.11,'pf','C3',3.36,-26.27,pan=-.19,lp=4340,hall=.33)
    x.note(21.43,'pf','G4',2.17,-26.32,pan=.13,lp=4370,hall=.36)
    x.note(23.17,'pf','F3',2.92,-28.02,pan=-.11,lp=3930)
    x.note(24.31,'pf','D4',2.81,-27.81,pan=.07,lp=4280)
    x.note(25.45,'hp','A3',2.39,-30.24,pan=-.27,hall=.47)
    # From here the erhu is at the listener's shoulder. Do not fill the space between the two phrases.
    x.mark(18.94,'她认出来了')
    x.line(18.94,'hu',[
        ('A4',.96,-1.39,dict(slide=(-97,.147),atk=.093,vib=13,expr=[.38,.91,1.,.83])),
        ('D5',1.63,.24,dict(leg=True,slide=(-186,.169),vib=24,expr=[.69,1.,.87,.67])),
        ('C5',.59,-1.29,dict(leg=True,vib=11,slide=(28,.082))),
        ('A4',.93,-.76,dict(leg=True,slide=(62,.109),vib=19)),
        ('G4',.67,-1.43,dict(leg=True,slide=(36,.083),vib=16)),
        ('F4',1.32,-1.17,dict(slide=(71,.146),vib=21,expr=[.57,.96,.81,.62])),
        ('G4',.53,-.3,dict(leg=True,slide=(-92,.123),vib=12)),
        ('A4',.43,-.31,dict(leg=True,vib=11)),
        ('G4',.32,-1.24,dict(leg=True,vib=7)),
        ('D4',2.42,-1.09,dict(slide=(132,.184),atk=.087,vib=21,expr=[.61,1.,.78,.69,.23],fall=-43,rel=.31))],
        -22.11,v=.47,pan=.034,hall=.344,void=.102,length=.998,lp=6570)
    x.mark(26.134,'掌心')
    x.note(26.134,'pf','D5',3.61,-28.33,pan=.13,lp=4030,hall=.42,void=.19)
    x.note(26.142,'stone','A5',3.107,-37.14,pan=-.12,hall=.48,void=.22)
    x.mark(28.,'空碗')
    x.note(28.138,'pf','F4',3.17,-27.41,pan=.17,lp=4130,hall=.48,void=.19)
    x.note(29.46,'pf','E4',3.71,-27.86,pan=.07,lp=4100,hall=.47,void=.19)
    x.note(31.09,'pf','D4',3.42,-26.13,pan=-.087,lp=3990,hall=.4,void=.14)
    x.note(30.64,'bowl','D5',4.33,-39.73,v=.13,pan=.14,hall=.46,void=.38,far=.16)
    # Thread of light: the instruments return in reverse order of attack.
    x.mark(34.,'米粒离碗')
    x.note(33.82,'vc','D3',5.17,-30.11,v=.24,atk=.61,pan=.19,expr=[.26,.66,.91,1.,.88])
    x.note(34.16,'pf','D3',3.74,-25.22,pan=-.16,lp=3900,hall=.34)
    x.note(34.74,'pf','A3',3.03,-26.16,pan=.12,lp=4330,hall=.38)
    x.note(35.59,'qin','D4',2.79,-26.81,pan=-.13,touch=16.,v=.29,hall=.45,void=.26)
    x.note(36.73,'hp','E4',2.61,-28.74,pan=-.36,hall=.46,void=.27)
    x.note(37.341,'stone','A5',3.82,-33.61,pan=.23,hall=.49,void=.41)
    x.bamboo(36.07,[('D4',1.31,-1.81,dict(slide=-51)),('E4',.54,-1.,dict(leg=True)),('G4',1.37,0,dict(leg=True,slide=-72)),('A4',1.66,-.72,dict(leg=True,fall=-25,expr=[.93,1.,.81,.13]))],-25.96,pan=.17,void=.19,air=-18.)
    x.strings(37.1,'G2 D3 E3 A3 D4',4.21,-30.47,v=.37,atk=.86,expr=[.23,.82,1.,.53,.08],void=.16)
    x.roll(38.09,'zheng','D4 E4 G4 A4 D5',1.72,2.03,-28.06,cres=2.38,pan=-.36,v=.31,touch=6.,lp=6570)
    x.choir(38.21,'D3 G3 A3 D4',2.96,-36.28,n=6,v=.41,syll='mu',hall=.62,void=.38,expr=[.13,.71,.94,.58,.11])
    # A single dry impact on the white bowl. F# is deliberately withheld until after the rice.
    x.mark(42.,'一粒米落地')
    x.note(42.025,'cup','D5',2.03,-32.23,pan=.04,v=.19,hall=.56,void=.32)
    x.note(42.49,'pf','D4',3.87,-26.37,pan=.04,lp=4960,hall=.37)
    x.note(42.91,'pf','A4',3.76,-26.17,pan=-.11,lp=5190,hall=.44)
    x.note(43.26,'pf','F#5',3.39,-26.76,pan=.17,lp=5220,hall=.51,void=.19)
    x.sub(42.23,'D1',5.89,-25.74,atk=1.06,shape=[.11,.56,.79,1.,1.17])
    x.strings(42.35,'D2 A2 D3 A3',5.86,-28.31,v=.56,atk=1.03,expr=[.13,.43,.74,.92,1.24])
    x.strings(43.29,'F#3 D4 E4 A4 D5',4.84,-29.13,v=.67,atk=.72,expr=[.11,.49,.73,.97,1.16],hall=.41)
    x.choir(43.27,'A3 D4 F#4 A4',4.93,-31.84,n=8,syll='ua',v=.68,expr=[.16,.58,.76,1.,1.29],hall=.63,void=.36)
    for i,p in enumerate('D3 A3 D4 E4 F#4 A4 D5 E5 F#5 A5 D6'.split()):
        b=43.97+3.527*(1.-(1.-i/11)**1.62)
        x.note(b,'hp',p,2.56,-28.11+.31*i,pan=-.51+.09*i,hall=.47,void=.34)
    x.swell(47.98,4.45,-29.34,'cym',release=2.19)
