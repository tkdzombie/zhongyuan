"""百夜行. A street passes in a rush, the paper money spins, the book opens and the world goes quiet."""
from beyond import *

def play(x):
    r=x.r
    crowd(x,-.23,-31.91,6.64,pan=(-.21,.16),shape=[.76,1.,.91,.51],hall=.47,void=.27)
    procession(x,-.18,-29.3,4.28,8,step=.54,hall=.32)
    weather(x,-.14,7.91,-32.44,'torch',pan=(.43,-.37),hall=.21)
    weather(x,6.91,12.17,-29.74,'wind',shape=[.42,.71,.96,1.06,.71,.83])
    passby(x,.04,-24.91,.77,(-.41,.58),1.34,style='wide')
    for j,b in enumerate((1.64,3.24,4.17,5.43,7.17,8.01)):
        side=(-1)**j
        rustle(x,b,-32.86+r.normal(),.437,(.29*side,.66*side),kind='silk',size=1.76,hall=.31)
        if j%2:chain(x,b,-35.43,.38,(.17*side,.43*side),size=1.06,hall=.37)
    for j,b in enumerate((8.03,9.69,11.06,12.03,14.26,15.04)):
        side=(-1)**j
        passby(x,b,-26.7+r.uniform(-1.43,.98),.713,(.21*side,.74*side),1.21,style='cloth')
        rustle(x,b+.12,-32.1,.471,-.51*side,kind='pages',size=1.17)
    passby(x,15.96,-22.24,.89,(.33,-.47),1.34,style='wide')
    weather(x,15.18,4.06,-31.42,'river',shape=[.29,.84,1.,.72,.19])
    for j,b in enumerate([16.42,17.13,18.29,20.33,21.18,22.07]):
        wing(x,b,-31.7,.17*(-1)**j,size=1.16)
        if j%2:passby(x,b+.59,-29.14,.449,(-.61,.67),.87,style='edge')
    sheen(x,16.33,-33.83,1.634,(.26,-.28),size=.91)
    passby(x,23.79,-21.84,.87,(.61,-.42),1.33,style='wide')
    rift(x,24.,-27.23,d=1.31,size=1.31)
    x.mark(24.,'望天')
    crush(x,24.,-26.89,61.2,d=2.11,p=.13,kind='stone')
    passby(x,27.59,-24.8,1.087,(-.3,.65),1.17,style='wide')
    train(x,28.78,-31.93,travel=1.94,pan=-1.,near=.48,speed=1.11,hall=.43,void=.36,ghost=.74,motor=.81)
    for j,b in enumerate((30.07,31.3,32.01,32.81,33.641,34.21,35.62)):
        side=(-1)**j
        passby(x,b,-27.1-(j%3)*1.16,.44,(.11*side,.77*side),1.21-.37*(j%2),style='edge',hall=.33,void=.16)
        if j%2:rustle(x,b,-32.77,.499,.31*side,kind='pages',size=1.54)
    passby(x,36.03,-24.2,.679,(.14,-.63),1.27,style='light')
    for j,b in enumerate((36.72,37.81,38.94,40.13,41.43,42.49)):
        wing(x,b,-31.1,.21*(-1)**j,size=1.41)
    metal(x,41.91,-34.4,.24,size=1.81,d=1.46)
    passby(x,43.61,-22.62,.93,(-.47,.53),1.31,style='wide')
    rustle(x,43.84,-29.41,.41,.23,kind='fold')
    weather(x,43.58,2.89,-35.79,'deep',shape=[.19,.64,1.,.57],hall=.41)
    # Accelerating rotation of the square-holed offering.
    for j,b in enumerate((44.07,45.68,46.97,47.97,48.76,49.32)):
        rustle(x,b,-30.96-j*.91,.324,(-.52,.53) if j%2 else (.53,-.52),kind='fold',size=1.13,hall=.44,void=.21)
    rift(x,49.979,-25.17,d=1.67,size=.94)
    passby(x,50.,-23.91,.773,(.67,-.81),1.19,style='wide')
    x.mark(53.94,'列车从上方穿过')
    train(x,53.94,-22.,travel=1.95,pan=1.,near=.94,speed=1.23,hall=.47,void=.27,ghost=.81,motor=.67)
    passby(x,54.83,-26.83,.62,(-.31,.76),1.14,style='edge',hall=.41)
    # A mask turns. The headpiece moves a fraction after the chin.
    x.mark(58.33,'面具正视')
    rustle(x,56.17,-34.3,.67,(.14,-.12),kind='sleeve',size=1.37)
    grating(x,56.481,-39.4,d=.766,pan=(.36,-.16),size=.73,kind='wood',hall=.43)
    chain(x,57.91,-36.33,d=.38,pan=(.16,-.11),size=.74,cres=False)
    throat(x,57.813,-36.22,d=.844,size=.81,hard=.37,hall=.73,void=.48)
    passby(x,59.93,-22.1,.78,(.64,-.56),1.46,lift=.24,style='wide',hall=.49)
    x.mark(60.,'殿门')
    crush(x,60.,-22.31,53.5,2.61,p=.23,hall=.57)
    weather(x,59.92,4.64,-32.42,'deep',shape=[.61,.87,.71,.19],hall=.38)
    for j,b in enumerate((60.63,61.31,62.24,63.04,64.17,65.6,66.57)):
        side=(-1)**j
        passby(x,b,-30.1,.746,(.16*side,.69*side),1.19+.06*j,style='mud',hall=.42)
        if j%2==1:spray(x,b,-31.73,p=.38*side,d=.58,size=.84,kind='torch',hall=.39)
    # As in ink.h, leaf i peaks at half the sweep. The outer corners snap once more at the table.
    for j in range(16):
        b=68.+(.072*j+.5*.688-.317)/1.039/x.b
        rustle(x,b,-36.01+r.uniform(-1.94,1.04),.274,(.51,-.46),-.067,'pages',size=1.11+.07*r.normal(),hall=.21)
        rustle(x,b,-39.3+r.uniform(-2.31,.72),.131,-.31,.258,'fold',size=1.13,hall=.21)
    x.mark(68.061,'第一页')
    weather(x,70.71,2.32,-32.07,'wind',shape=[.09,.41,.71,1.07])
    rift(x,74.19,-25.7,d=1.34,size=1.31)
    x.mark(74.17,'卷宗飞散')
    weather(x,73.91,5.93,-28.1,'wind',shape=[.69,.91,.73,.96,1.19])
    for j in range(32):
        b=74.17+j*.389+r.normal()*.183
        side=(-1)**j
        rustle(x,b,-33.91+r.uniform(-2.13,1.17),r.uniform(.211,.532),(-.13*side,.73*side),kind='pages',size=r.uniform(.78,1.51),hall=.36,void=.166)
        if j%5==1:passby(x,b,-29.42,.617,(-.71*side,.54*side),1.36,style='cloth',hall=.43)
    for j,b in enumerate((80.576,81.799,82.934,84.32)):
        wing(x,b,-30.97,.19*(-1)**j,size=1.24)
    passby(x,80.,-24.41,1.14,(.67,-.67),1.17,style='edge',hall=.34)
    passby(x,83.916,-22.13,1.21,(-.64,.77),1.27,style='light',hall=.43)
    sheen(x,84.07,-32.78,1.47,pan=(.43,-.46),size=1.27)
    rift(x,87.61,-21.07,2.81,.96,pan=(.44,-.49))
    x.mark(87.73,'镜内')
    crush(x,87.58,-25.6,49.2,.45,kind='glass',hall=.31,void=.029)
    # Leave a faint paper breath beyond the cut. No score under it.
    rustle(x,90.64,-43.2,.573,.07,kind='fold',size=1.48,hall=.37,void=.47)
    weather(x,91.81,2.21,-47.4,'room',shape=[.09,.41,.76,.97])
