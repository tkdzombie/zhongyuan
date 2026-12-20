"""鹤归. At first one wing moving the air, then a flock; lightning throws sound beyond the glass."""
from beyond import *
from sound_d import strokes
def flock(x,b,d,g,n=22):
    r=x.r
    for j in range(n):
        side=(-1)**j
        p=r.uniform(.13,.84)*side
        at=b+r.uniform(0.,d)/x.b
        gain=g+r.uniform(-6.,1.)
        rustle(x,at,gain,.28+r.uniform(.062,.29),(-p*.43,p),kind='pages',size=r.uniform(.77,1.76),hall=.27,void=.12)
        if j%3==0:wing(x,at-.236,gain+1.77,p,size=r.uniform(.73,1.54),hall=.33,void=.096)
def play(x):
    x.mark(.0,'穿越披帛')
    weather(x,-.17,5.67,-28.84,'wind',shape=[.84,1.,.76,.82,.47])
    for j,b in enumerate((0.,1.48,2.,4.,5.21,7.,8.,9.5)):
        p=.61*(-1)**j
        rustle(x,b,-30.71-.79*(j%3),.867,(-p,p),kind='sleeve',size=1.84,hall=.41)
        passby(x,b,-26.42-(j%2)*1.94,.976,(-p*.71,p),1.73-.14*(j%3),style='wide',hall=.27)
    jewels(x,3.41,-36.1,d=1.79,pan=(-.49,.63))
    jewels(x,7.41,-35.74,d=1.43,pan=(.46,-.51))
    x.mark(10.,'展翼')
    passby(x,9.944,-26.96,1.06,(-.46,.23),.73,style='light',hall=.43,void=.31)
    for j,b in enumerate((10.019,11.72,12.94,14.,15.27,16.38,17.49)):
        wing(x,b,-29.21-(j%3)*1.64,pan=.17*(-1)**j,size=1.51-j*.053,hall=.36,void=.14)
    sheen(x,10.01,-35.24,d=2.93,size=1.11)
    weather(x,10.41,4.17,-35.06,'wind',shape=[.47,.19,.48,.97])
    passby(x,17.51,-25.2,1.04,(.43,-.41),1.47,style='wide',hall=.36)
    x.mark(18.1,'应声而起')
    rift(x,18.098,-24.61,d=1.57,size=1.21)
    flock(x,18.24,6.36,-34.31,38)
    weather(x,18.69,6.94,-29.11,'wind',shape=[.69,.97,.81,.61,1.,.78])
    weather(x,23.63,4.32,-30.86,'river',shape=[.13,.73,.91,.87,.63])
    for j,b in enumerate((18.28,20.,21.43,22.64,23.81,24.73,25.96,26.8,28.,29.37,30.1,31.41)):
        p=.764*(-1)**j
        passby(x,b,-24.47 if b==28. else -27.-(j%3)*.87,.616,(-p*.34,p),1.26-.09*(j%3),style='edge' if j%4!=0 else 'wide',hall=.26)
    wing(x,27.79,-29.81,.13,size=1.46)
    spray(x,28.04,-26.93,d=1.41,size=1.91,hall=.31,kind='wash')
    x.mark(32.5,'逆流 · 水岸拉升')
    weather(x,31.25,5.936,-27.16,'fall',shape=[.41,.86,.96,.89,1.,.81,.54,.17],hall=.28)
    rift(x,32.416,-25.49,2.13,1.34,pan=(.41,-.52))
    for j,b in enumerate((32.51,34.,35.5,36.25,37.5,38.31,39.,41.,42.481)):
        p=.63*(-1)**j
        passby(x,b,-25.31-(j%2)*1.37,.824,(-p,p),1.23+(j%3)*.13,style='wide' if j%2 else 'edge',hall=.32,void=.11)
        if j%2==0:spray(x,b,-27.4,d=1.05,size=1.593,p=(-p,p),kind='spray',hall=.33,void=.17)
    flock(x,32.47,4.86,-34.56,27)
    # Dark water drops away a moment before the overhead city is visible.
    for j,(b,p) in enumerate(((32.47,.21),(35.49,-.41),(38.32,.17))):
        thunder(x,b,-24.63+j*.49,p,dt=.056,d=2.48-j*.23,near=.78,hall=.31,void=.132)
    passby(x,43.23,-23.79,.996,(.08,-.17),.69,style='light',hall=.21,void=.117)
    sheen(x,43.4,-37.64,1.767,pan=(-.28,.33),size=.716,hall=.47,void=.34)
    x.mark(44.,'悬城')
    weather(x,43.9,5.76,-34.86,'deep',shape=[.18,.31,.73,1.,.81],hall=.37)
    weather(x,44.43,6.74,-35.21,'rain',shape=[.18,.4,.78,.97,.76,.69],hall=.32)
    thunder(x,45.916,-25.31,.21,dt=.221,d=3.96,near=.497,hall=.43,void=.21)
    thunder(x,46.262,-28.21,-.47,dt=.323,d=2.36,near=.38,hall=.47,void=.217)
    thunder(x,49.986,-25.87,-.29,dt=.317,d=3.54,near=.61,hall=.49,void=.19)
    x.mark(51.675,'近雷')
    thunder(x,51.681,-21.48,.08,dt=.026,d=3.89,near=1.11,hall=.461,void=.24)
    thunder(x,52.321,-25.87,.47,dt=.082,d=2.07,near=.844)
    flock(x,53.86,2.76,-32.51,18)
    passby(x,53.973,-22.46,.91,(.29,-.61),1.73,style='wide',hall=.34)
    weather(x,54.23,4.77,-30.16,'lane',shape=[.64,.87,.71,1.,.47],hall=.34)
    for j,b in enumerate((54.7,55.13,56.27,57.09,58.41,59.81)):
        p=.66*(-1)**j
        passby(x,b,-25.41-(j%2)*1.69,.79,(-p*.26,p),1.49-.16*(j%3),style='edge' if j%2 else 'wide',hall=.38)
        if j%2==0:rustle(x,b,-29.47,.39,-p*.51,kind='pages',size=1.23,hall=.35)
    x.mark(60.3,'落城')
    weather(x,59.84,5.17,-31.31,'wind',shape=[.61,.91,.96,.73,.51])
    for j,b in enumerate((60.3,61.5,63.,64.031,64.31,67.137)):
        p=.33*(-1)**j
        thunder(x,b,-24.38 if j!=3 else -21.741,p,dt=.073 if j!=3 else .0,d=2.73 if j!=3 else 4.54,near=.736+.06*j)
        if j<3:passby(x,b,-26.63,.84,(p,-p),1.84,style='mud',hall=.38)
    x.mark(64.,'重合')
    crush(x,64.,-20.86,f0=49.12,d=2.78,kind='stone',hall=.44,void=.24)
    crush(x,64.19,-26.96,f0=97.9,d=2.413,p=-.34,kind='iron',hall=.47,void=.19)
    spray(x,64.03,-25.66,d=1.67,size=2.12,kind='wash',hall=.34)
    rift(x,64.,-24.53,2.09,size=1.46,up=False)
    passby(x,67.93,-24.79,1.04,(-.54,.51),1.66,style='wide',hall=.41)
    weather(x,68.01,6.99,-32.29,'torch',pan=(.46,-.31),hall=.39)
    x.mark(68.47,'铜光')
    for j,b in enumerate((68.47,69.31,70.,72.,73.41)):
        p=.53*(-1)**j
        sparks(x,b,-31.38-j%2,p,.694,1.27)
        if j%2==0:metal(x,b,-29.17+j*.51,-p*.71,size=1.94,d=1.74,hall=.47)
    passby(x,71.76,-24.83,1.25,(.17,-.46),1.83,style='wide',hall=.34)
    x.mark(72.,'鼓回答了门关')
    strokes(x,72.,-23.26)
    passby(x,74.,-27.06,.749,(-.44,.24),1.71,style='mud')
    passby(x,79.846,-22.93,.934,(.48,-.41),1.37,style='wide',hall=.34)
