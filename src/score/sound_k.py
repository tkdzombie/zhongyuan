"""万家. Flame hits the water and ignites ten thousand rooms, then a tiny dry paper sound at the kiss."""
from beyond import *

def fireflies(x,b,g,d=1.27,pan=(-.63,.51),lift=True):
    # Grain-sized lights. Independent decay, coloured by the first two intervals of the score.
    r=x.r;t=sec(d);dust=np.zeros((len(t),2),'f')
    for _ in range(round(159*d)):
        u=r.uniform(.0,1.);p=pan[0]+(pan[1]-pan[0])*u
        start=count((d-.17)*u)
        f=hz(midi(r.choice('A4 D5 E5 G5 A5 D6 E6'.split())))*r.choice([1.,2.,4.])*r.uniform(.977,1.024)
        if f>11300:continue
        q=t[:count(r.uniform(.036,.167))]
        w=np.sin(q*TAU*f+r.uniform(.0,TAU))+.41*np.sin(q*f*TAU*(1.37+q*.23))
        w*=r.uniform(.16,1.)**1.78*np.exp(-6.31*q/q[-1])*smooth(q/.0047)
        paste(dust,pan2(w,p,.83),start)
    dust+=.034*field(r,d,2310,11320)*flow(r,t,.46,41.)[:,None]
    weight=smooth(t/d)*.866+.19 if lift else 1.-smooth(t/d)*.91
    x.place(b,fade(dust*weight[:,None],d*.11,d*.143),g,.0,.17,.49,.31,mode='avg',voice=('fireflies',))
def softwing(x,b,g,pan,size=1.,hall=.21):
    rustle(x,b,g-1.16,.251*size,pan,-.051*size,'silk',size*1.41,hall,.09)
    rustle(x,b,g-6.3,.139*size,pan,.057*size,'fold',size*1.18,hall,.09)
    passby(x,b,g+.77,.334*size,pan,weight=1.434*size,style='cloth',hall=hall)
def play(x):
    x.mark(0.,'穿日')
    rift(x,-.05,-25.09,1.19,size=1.17,up=False)
    weather(x,-.09,3.617,-29.36,'wind',shape=[.57,.91,.83,.71,1.])
    weather(x,-.24,3.73,-31.74,'torch',shape=[1.,.74,.67,.86,1.])
    sheen(x,.0,-31.36,d=1.736,pan=(.13,-.46),size=1.16,hall=.49,void=.26)
    passby(x,1.97,-25.17,1.41,(-.51,.61),1.731,style='wide',hall=.41)
    throat(x,1.867,-26.79,2.04,pan=(.47,-.21),size=1.14,hard=.63)
    passby(x,4.517,-24.07,1.41,(.46,-.53),1.53,style='mud',hall=.47)
    rift(x,5.468,-25.67,1.68,1.89,pan=(.31,-.03))
    x.mark(5.5,'入水')
    thunder(x,5.511,-22.77,-.04,dt=.01,d=3.93,near=.837,hall=.41,void=.24)
    spray(x,5.493,-20.89,p=(.13,-.21),d=2.913,size=3.31,kind='wash',hall=.42,void=.24)
    crush(x,5.499,-22.43,48.3,2.07,.02,kind='water',hall=.41)
    weather(x,5.487,7.23,-27.11,'sea',shape=[.39,.91,.84,1.,.83,.71,.94,.77,.51])
    weather(x,6.114,5.21,-30.13,'fall',shape=[.11,.69,.78,.97,.34,.59,1.,.41],pan=(.33,-.29),hall=.31)
    for j,b in enumerate((6.07,7.,7.667,8.5,9.75,10.,11.33,12.,14.,15.631)):
        p=.61*(-1)**j
        spray(x,b,-26.11-1.17*(j%3),p=(.04,p),d=1.07,size=1.38+.19*(j%3),kind='spray' if j%2 else 'wash',hall=.29)
        if j%2==0:passby(x,b,-26.48,.793,(p,-p),1.61,style='wide',hall=.31)
    fireflies(x,7.47,-39.69,2.61,(.49,-.41))
    x.mark(12.6,'一盏莲灯')
    drop(x,12.591,-31.37,p=.14,kind='water',size=.91,hall=.34)
    rustle(x,12.886,-31.69,.493,(.21,-.31),kind='fold',size=1.31,hall=.31)
    passby(x,13.547,-21.93,.697,(.24,.81),.76,style='edge',hall=.34)
    passby(x,14.638,-25.24,.84,(-.14,-.71),1.38,style='wide',hall=.36)
    sheen(x,14.36,-34.76,d=2.08,pan=(-.41,.61),size=1.033,hall=.49)
    rift(x,15.963,-24.97,1.81,1.46)
    x.mark(16.,'珠帘横江')
    passby(x,16.119,-22.67,1.674,(-.76,.63),1.86,style='wide',hall=.44)
    spray(x,16.179,-25.61,p=(-.76,.76),d=2.34,size=2.84,kind='torch',hall=.41,void=.23)
    weather(x,15.864,6.71,-30.16,'wind',shape=[.89,.71,.87,.94,.68,.43,.71],hall=.38)
    weather(x,16.19,5.23,-33.94,'river',shape=[1.,.71,.47,.17],hall=.39)
    for j,b in enumerate((16.77,18.,19.11,20.,22.,23.51)):
        p=.69*(-1)**j
        passby(x,b,-27.61-1.04*(j%3),1.26,(p,-p),2.31-.017*j,style='cloth',hall=.43,void=.17)
        if j%2:rustle(x,b,-31.47,1.317,(-p,p),kind='sleeve',size=2.43,hall=.46)
    x.mark(20.,'后土照临')
    jewels(x,18.49,-35.61,3.39,pan=(.63,-.54),hall=.61,void=.34)
    rift(x,19.971,-26.21,2.08,1.57,pan=(.21,-.13))
    x.sub(20.,'G1',3.79,-25.34,atk=.037,level=1.37,drift=1.31,shape=[1.,.68,.41,.11])
    sheen(x,20.,-34.41,d=3.17,pan=(-.36,.61),size=1.16,hall=.54,void=.34)
    fireflies(x,21.91,-38.37,2.14,(.63,-.41),lift=False)
    x.mark(24.,'窗上流光')
    weather(x,23.89,4.01,-31.77,'lane',shape=[.63,.89,.71,.53,.21],hall=.37)
    for j,b in enumerate((24.,25.,26.031,27.,28.,29.17)):
        p=.63*(-1)**j
        passby(x,b,-26.34-.781*(j%3),.67,(p*.11,p),1.34,style='edge' if j%2 else 'wide',hall=.37)
        sparks(x,b,-32.77+.33*j,p,d=.663,s=1.11)
    rift(x,25.68,-26.67,1.309,1.11,pan=(.31,-.43))
    fireflies(x,25.67,-37.31,2.516,(-.73,.79))
    x.mark(30.,'点朱砂的鹤')
    passby(x,29.91,-23.74,.719,(-.41,.36),1.31,style='light',hall=.41,void=.24)
    jewels(x,29.84,-35.81,1.13,pan=(-.41,.21))
    weather(x,30.13,7.577,-28.36,'wind',shape=[.41,.61,.83,.91,1.,.74,.86,.63,.67,.34])
    sheen(x,30.042,-33.64,d=1.711,pan=(.41,-.46),size=.811)
    for j,b in enumerate((30.,31.67,33.33,35.,36.,37.73,38.,39.71,40.,41.,42.5,43.51)):
        p=.67*(-1)**j
        if j not in (7,9):wing(x,b,-29.67-1.61*(j%2),.23*(-1)**j,size=1.79-.071*j,hall=.34)
        if j not in (5,7):passby(x,b,-25.96+.16*j,.86,(.11*p,p),1.09+.31*(j%3),style='wide' if j%2 else 'edge',hall=.29)
    x.mark(39.71,'飞越车头')
    train(x,40.131,-19.713,travel=2.36,pan=-1.,near=.947,speed=1.09,hall=.26,void=.091,motor=1.07)
    passby(x,40.341,-22.31,.74,(.23,-.67),1.43,style='wide',hall=.23)
    passby(x,43.543,-22.79,.779,(.37,-.41),1.41,style='wide',hall=.19)
    x.mark(44.,'骤静')
    weather(x,43.946,8.37,-40.04,'river',shape=[.11,.46,.91,1.,.83,.63,.37,.54,.87],hall=.19)
    weather(x,44.07,6.96,-41.19,'wind',shape=[.76,1.,.61,.47,.27,.14,.08],hall=.27)
    for j,b in enumerate((44.51,45.66,46.81,47.965,49.13,50.29,51.43,52.59)):
        softwing(x,b,-37.41 if j<3 else -35.91-1.57*(j-3),pan=.163-.053*j,size=.83+.037*j,hall=.21)
    x.mark(49.6,'从灯里来')
    drop(x,49.51,-36.77,.21,size=.81,kind='water',hall=.27)
    fireflies(x,48.74,-44.17,2.11,pan=(.47,.26))
    sheen(x,49.423,-46.17,1.87,pan=(.47,.17),size=.78,hall=.47,void=.23)
    rustle(x,51.627,-38.71,.461,.27,kind='silk',size=.91,hall=.23)
    x.mark(54.3056,'相触')
    rustle(x,54.26,-36.17,.107,.014,kind='fold',size=.76,hall=.27)
    # Same piece of porcelain as the first reel, here attenuated to a speck.
    grain(x,54.3056,-39.07,p=.02,hero=True)
    fireflies(x,54.663,-43.93,2.47,pan=(.0,.46),lift=False)
    sheen(x,55.061,-47.91,1.97,pan=(.06,.31),size=1.27,hall=.57,void=.31)
    weather(x,55.11,2.56,-41.83,'torch',shape=[.27,.61,.73,.91,.43],pan=.19)
    drop(x,57.17,-36.71,.13,size=1.037,kind='water',hall=.24)
    x.mark(58.,'天光')
    weather(x,57.81,4.46,-33.81,'wind',shape=[.16,.41,.71,.89,.74,.47],hall=.27)
    for j,b in enumerate((58.477,59.667,60.86,62.05,63.237)):
        softwing(x,b,-33.26-1.076*j,pan=.14*(-1)**j,size=1.114-.06*j,hall=.21)
    passby(x,60.614,-29.33,1.41,(.36,-.47),1.31,style='wide',hall=.27)
    passby(x,62.924,-30.73,1.37,(-.34,.41),.86,style='light',hall=.39,void=.21)
