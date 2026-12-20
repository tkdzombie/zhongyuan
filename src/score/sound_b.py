"""山城. A series of rain surfaces from the train roof to an umbrella, then open water."""
from foley import *
def play(x):
    weather(x,-.33,23.38,-30.16,'wind',shape={0:.74,.19:.86,.27:1.,.43:.63,.54:.3,.73:.33,.78:1.,1.:.82})
    weather(x,1.26,12.21,-37.4,'rain',shape=[.51,.39,.57,.83,.49])
    passby(x,.47,-24.71,.81,(-.25,.64),.85,style='wide')
    passby(x,1.71,-26.1,1.31,(.41,-.4),1.29,style='air')
    # The near ropes play a dispersed glissando while the train shrinks in the frame.
    for i,b in enumerate([2.12,2.36,2.65,3.,3.37,3.82]):
        passby(x,b,-33.6-i*.63,.27,(-.52,.68),.71+i*.046,style='edge')
    passby(x,6.67,-30.26,1.94,(-.21,-.49),1.29,style='wide')
    passby(x,10.04,-22.4,.7,(-.68,.41),.72,style='edge')
    passby(x,11.38,-26.3,1.15,(.51,-.21),1.19,style='wide')
    passby(x,13.17,-26.84,1.34,(-.58,.46),.91,style='air')
    passby(x,15.92,-21.8,.681,(-.7,.5),1.36,style='wide')
    x.mark(19.93,'车头从镜头右侧擦过')
    train(x,19.93,-22.31,travel=4.92,near=1.,pan=1.,speed=1.31,hall=.284)
    for i in range(13):
        b=16.31+i*.532+np.sin(.9*i)*.113
        passby(x,b,-31.1-(i%3),.218,(.06,-.71),.79,style='edge')
    # Winding up the rail on the instant of the cut.
    x.mark(24.,'轮轨')
    weather(x,23.83,2.86,-24.83,'deep',shape=[.49,1.,1.17,.79,.97],pan=.24)
    y=sec(2.67)
    shape=smooth(y/.031)*smooth((2.57-y)/.12)
    r=x.r
    hum=field(r,2.67,150,1781,1)*.47
    for k,(f,amp) in enumerate([(124,.71),(209,.42),(418,.38),(987,.27),(1509,.12),(2517,.136)]):
        hum+=amp*osc(f*(1.+.0032*changed(y,r,11)+.00097*np.sin(49*y)))*flow(r,y,.34,21)
    hum*=shape*(.76+.21*np.cos(55*y)+.13*np.sin(144*y))
    x.place(24.,hum,-27.4,[.13,.42,.07,-.23],.16,.21,.06,mode='avg')
    for i,b in enumerate([25.23,26.,26.44,27.46]):
        x.mark(b,'火星')
        sparks(x,b,-26.34+i*.69,d=[.32,.39,.5,.44][i],s=1.26-.12*i)
        crush(x,b,-28+1.16*i,92,.48,p=.15,kind='iron',hall=.13,void=.01)
    passby(x,27.91,-21.51,1.072,(.55,-.48),1.46,lift=.38,style='wide')
    for j in range(10):
        b=28.42+.149*j+.0156*j*j
        passby(x,b,-30.13-j*.18,.23,(.55,-.68),1.14-.051*j,style='edge')
    passby(x,32.32,-24.62,1.04,(.43,-.31),1.4,style='wide')
    passby(x,35.68,-25.,2.13,(-.42,.34),1.47,style='air')
    weather(x,33.,16.1,-35.82,'river',shape=[.16,.44,.93,.6,.73,.56,.45,1.04])
    weather(x,35.8,11.78,-35.38,'lane',shape=[.81,1.,.86,.89,.65,.36])
    weather(x,40.32,6.37,-37.18,'roof',shape=[.28,.94,.81,.33,.11],pan=-.18)
    # Droplets heard through the umbrella cloth.
    for i in range(29):
        drop(x,41.38+r.uniform(0,7.32),r.uniform(-43.,-36.8),r.uniform(-.72,.62),size=r.uniform(.64,1.18),kind='tap',hall=.11)
    rustle(x,42.,-33.91,.82,-.28,kind='sleeve',size=1.19)
    rustle(x,45.17,-35.17,.86,-.38,kind='silk',size=.74)
    weather(x,47.68,5.86,-39.3,'torch',shape=[.48,1.,.73,.82,.21])
    passby(x,49.78,-32.24,.84,(.38,-.41),.63,style='air')
    spray(x,49.77,-36.1,p=.23,d=.27,size=.67,kind='torch')
    spray(x,50.61,-37.6,p=.17,d=.177,size=.82,kind='torch')
    spray(x,51.58,-31.8,p=.11,d=.51,size=.96,kind='torch')
    rustle(x,53.93,-35.03,.68,.07,kind='fold')
    rustle(x,56.52,-34.37,.87,(-.19,.12),kind='sleeve',size=1.37)
    weather(x,53.,8.67,-36.32,'river',shape=[.18,.31,.72,.82,.91,1.,.87])
    x.mark(57.78,'灯底贴水')
    spray(x,57.75,-30.7,(-.11,.21),d=.673,size=1.03,kind='water')
    drop(x,57.83,-30.25,p=.17,size=1.47,kind='water')
    drop(x,58.79,-36.08,p=-.42,size=.89,kind='water')
    spray(x,59.9,-35.41,(-.11,.46),d=1.43,size=1.14,kind='wash')
    drop(x,61.28,-37.4,p=.31,size=.63,kind='water')
    rustle(x,62.4,-38.24,.36,-.13,kind='fold')
