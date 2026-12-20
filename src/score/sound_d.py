"""开关. One chamber under the water. One stone throat large enough to conceal a city."""
from beyond import *
from music_d import CALL

def strokes(x,b,g=-23.4,dt=0.):
    for j,(at,adj) in enumerate(CALL):
        p=(-1)**j*.29
        passby(x,b+at,g+adj-.43,.324,(-p,p),1.33,dt=dt-.026,style='cloth',hall=.37)
        spray(x,b+at,g+adj-6.36,p=(-.29,.43),d=.405,size=1.94,dt=dt+.016,kind='torch',hall=.36)
        x.drum(b+at,g+adj-6.73,'rim',pan=p,tun=.46+.043*(j%3),dt=dt+.013,hall=.41)
def play(x):
    r=x.r
    weather(x,-.71,7.36,-27.7,'submerged',shape=[.46,.84,.66,.72,1.04],hall=.24)
    bubbles=stipple(r,6.87,41,153,1441,.41,.084,'water')
    x.place(0.,fade(filt(bubbles,128,1301),.24,.51),-35.2,(.27,-.145,-.39,.38),.12,.39,.24,mode='hit',shape=[.64,1.,.48,.87])
    for j in range(8):
        drop(x,1.12+j*1.67+r.uniform(-.38,.34),-40.32+r.uniform(-1.1,.74),p=r.uniform(-.71,.79),size=r.uniform(.773,1.67),kind='water',hall=.47,void=.29)
    x.perc(2.63,'susCymb1-bow-3',-39.32,.31,.41,dur=3.2,lp=1430,hall=.52,void=.47)
    passby(x,7.93,-32.,1.81,(-.46,.47),2.37,style='mud',hall=.26)
    passby(x,12.,-28.7,1.31,(-.52,.46),2.18,style='mud',hall=.24)
    x.mark(16.33,'越过水线')
    rift(x,16.21,-27.61,d=1.83,size=2.)
    spray(x,16.22,-22.46,(-.57,.61),d=1.43,size=1.46,kind='spray',hall=.49)
    for j in range(11):
        drop(x,16.35+r.random()*2.,r.uniform(-38.,-32.),p=r.uniform(-.72,.63),kind='water',size=r.uniform(.67,1.53),hall=.39)
    weather(x,16.,7.31,-29.36,'wind',shape=[.41,.81,1.,.96,.57],hall=.31)
    passby(x,19.86,-22.6,.89,(-.47,.27),1.86,style='wide',hall=.34)
    thunder(x,20.,-21.02,p=-.53,d=4.13,near=.83)
    thunder(x,23.82,-23.9,p=.61,d=3.16,near=.65)
    weather(x,20.,6.07,-31.31,'torch',shape=[.29,1.,.79,.44],hall=.33)
    passby(x,27.88,-23.81,.54,(.14,-.83),.71,style='edge')
    for j in range(6):
        metal(x,28.02+j,-28.32+j*.37,p=.32-j*.117,size=1.46-.12*j,d=.91,hall=.48)
        passby(x,28.12+j,-31.07,.316,(.61,-.57),.87+j*.091,style='edge')
    weather(x,33.54,6.91,-30.41,'deep',shape=[.42,.84,1.,.61])
    rift(x,36.,-24.31,d=1.14,size=.94)
    x.mark(36.,'兽眼骤亮')
    spray(x,36.,-24.96,d=1.26,size=1.74,kind='torch')
    throat(x,35.91,-25.94,d=2.04,pan=-.16,size=1.14,hard=.59)
    sheen(x,36.09,-36.42,d=1.19,size=2.14)
    grating(x,40.,-29.7,d=1.64,pan=(.15,-.61),size=.974,kind='metal')
    passby(x,43.86,-24.,.64,(-.34,.57),1.4,style='wide')
    x.mark(44.,'六米铜环回撞')
    metal(x,44.,-19.29,p=.14,size=2.78,d=3.14,hall=.49,void=.31)
    crush(x,44.,-20.6,57.,1.491,.19,kind='iron',hall=.51)
    metal(x,44.58,-26.11,p=-.23,size=2.93,d=1.64)
    x.mark(48.,'锁链绷直')
    chain(x,45.93,-23.2,d=.916,pan=(.7,-.41),size=1.12)
    metal(x,48.09,-21.07,p=.17,size=1.93,d=1.26,hall=.51)
    chain(x,48.11,-26.74,d=1.14,pan=(-.62,.38),size=1.25,cres=False)
    passby(x,49.22,-25.41,.563,(.61,-.71),.91,style='edge')
    # Reserve all of D08 for the close drum head.
    strokes(x,52.)
    thunder(x,60.,-23.83,p=.31,d=3.36,near=.52)
    weather(x,60.,6.63,-28.22,'deep',shape=[.19,.74,1.,.78,.58],hall=.31)
    grating(x,61.45,-26.01,5.91,(-.72,-.33),size=1.31,hall=.43)
    grating(x,61.97,-27.78,5.67,(.71,.28),size=1.09,hall=.44)
    for k,b in enumerate([62.,63.94,66.,68.,72.07,75.78]):
        if k%2==1:chain(x,b,-30.7,d=1.16,pan=(-.36,.59),size=1.97,cres=False)
        crush(x,b,-24.63-1.51*(k%3),f0=61.+k,d=1.71,p=.41*(-1)**k,hall=.41)
    weather(x,67.47,4.21,-28.71,'torch',pan=-.37,hall=.26)
    weather(x,67.31,4.83,-28.17,'wind',shape=[.29,.66,.83,1.27,.76],hall=.39)
    passby(x,70.33,-26.22,1.6,(-.61,.69),1.36,style='wide')
    for j,b in enumerate((70.,72.1,73.5,74.,74.8,75.16)):
        rustle(x,b,-31.71+r.normal(),.4,(-.61,.78) if j%2 else (.41,-.67),kind='pages',size=1.43,hall=.26)
    rift(x,76.,-25.66,1.38,1.113)
    passby(x,76.06,-24.51,.634,(.47,-.31),.83,style='light',hall=.46,void=.33)
    wing(x,76.51,-29.11,.03,size=1.91,hall=.39,void=.33)
    sheen(x,76.19,-35.25,1.636,pan=(-.46,.41),size=1.38)
    passby(x,79.31,-22.46,1.25,(.73,-.69),1.73,style='wide',hall=.41,void=.16)
    weather(x,79.71,7.21,-26.94,'wind',shape=[.41,.92,.72,.87,1.04])
    weather(x,85.31,3.34,-31.57,'river',shape=[.34,1.,.8,.21])
    for j in range(9):
        b=80.61+1.46*j
        side=(-1)**j
        passby(x,b,-27.56+r.uniform(-1.34,1.02),.574+(.29 if j%2 else .0),(-.01,.69*side),1.28,style='cloth')
        if j in (1,3,4,7):wing(x,b+.672,-31.57,.25*side,size=.91)
        if j%3==1:metal(x,b+.38,-34.49,p=.53*side,size=1.61,d=1.26,hall=.44)
    passby(x,87.91,-24.55,.96,(.61,-.49),1.14,style='wide')
    rift(x,95.94,-22.61,2.65,1.314,pan=(-.41,.13))
