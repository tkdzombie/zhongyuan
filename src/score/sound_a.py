"""秋尝. Rain on a pane seen from inside, a clock, a near-silent room."""
from foley import *
def play(x):
    weather(x,0,35.91,-40.3,'room',shape=[.8,1.,1.07,.94,.76,.84,1.,1.,.53],dt=-.08)
    weather(x,0,11.4,-33.3,'roof',shape={0:.64,.06:1.,.29:.91,.56:.56,.612:.15,1:.02},dt=-.095,pan=.04)
    weather(x,6.69,31.4,-40.35,'rain',shape={0:.17,.14:.46,.33:.65,.46:.58,.64:.44,.77:.6,.82:1.,.92:1.1,1:.99},hall=.044)
    weather(x,42.35,6.84,-30.3,'lane',shape=[.12,.64,.96,1.,.48],pan=.05)
    x.mark(4.17/x.b,'窗外轨道')
    train(x,4.17/x.b,-28.15,travel=4.51,pan=1.,near=.25,speed=.83,hall=.13)
    # Do not sync the wall clock to 72 BPM.
    for i in range(34):
        sec_=.38+i
        g=-38.4 if i<7 else -35.6 if i<17 else -38.8 if i<24 else -42.8
        tick(x,sec_/x.b,g-i%2*1.54,i,p=-.38)
    for t,g,p,w in [(.23,-35,.27,.63),(.61,-32,-.18,1.3),(1.25,-34,.58,.77),(1.489,-37,.09,.57),(1.84,-32,-.34,1.13),(2.53,-35.,-.58,1.2),(2.81,-33.2,.42,.89),(3.24,-36.,-.26,1.31),(4.41,-39.,-.13,1.1)]:
        drop(x,t/x.b,g,p,size=w)
    rustle(x,7.93,-33.,.51,-.42,kind='sleeve',size=1.31,dt=-.17)
    for i in range(5):
        when=.684+.5416*i
        grain(x,8.,[-33.45,-32.8,-33.5,-33.,-34.85][i],p=[.31,.16,-.04,-.09,-.25][i],dt=when,hero=False)
    x.mark(8+3.73333/x.b,'一粒米')
    grain(x,8.,-32.06,p=-.24,dt=3.733333)
    x.note(8.+.683/x.b,'cup','D5',2.83,-38.2,v=.14,pan=-.065,hall=.17,void=.11)
    rustle(x,13.93,-39.2,.8,-.17,kind='sleeve',dt=-.25)
    weather(x,13.7,4.25,-45,'torch',shape=[.18,.95,.67,.28],pan=-.32)
    rustle(x,19.91,-38.2,.66,-.17,kind='fold',dt=-.196, size=1.33)
    rustle(x,23.74,-40.7,1.1,.11,kind='silk',size=1.5)
    x.perc(27.71,'BellTree_Stroke3_v1_Sum',-46.2,-.28,.78,dur=2.31,hall=.65,void=.38,lp=5100)
    rustle(x,34.13,-37.7,.729,.3,kind='sleeve',size=1.64)
    rustle(x,35.82,-33.1,.591,(-.16,.32),kind='fold',dt=-.118)
    rustle(x,38.53,-37.4,.69,.09,kind='fold',size=1.13)
    passby(x,41.98,-33.6,1.12,(-.32,.2),.9,style='cloth')
    passby(x,44.22,-28.,2.87,(.23,-.35),1.27,lift=.37,style='wide')
    train(x,39.71/x.b,-20.25,travel=1.64,pan=1.,near=.91,speed=1.56)
    x.mark(39.71/x.b,'列车切镜')
