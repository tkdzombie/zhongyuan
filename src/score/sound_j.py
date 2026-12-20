"""两界潮. A train with two sets of reflections, a struck bell in its own voice, a fire-breathing kite."""
from firevoice import *
from sound_i import flock

def play(x):
    x.mark(0.,'桥顶')
    weather(x,-.36,5.64,-30.41,'lane',shape=[.61,.71,.97,.84,.46])
    flock(x,-.08,3.17,-33.13,18)
    train(x,1.33,-24.17,travel=4.03,pan=1.,near=.63,speed=1.074,hall=.37,void=.26,ghost=.37,motor=.83)
    for j,b in enumerate((.37,1.51,2.73,3.67,4.49,5.31,6.09,6.77,7.43)):
        side=(-1)**j
        passby(x,b,-26.74-.63*(j%3),.643,(.04*side,.63*side),1.36-.13*(j%3),style='edge',hall=.31)
        if j%2==0:metal(x,b,-34.11,.38*side,size=1.81,d=.77)
    x.mark(8.2,'另一辆车')
    thunder(x,8.2,-23.86,-.41,dt=.04,d=1.86,near=.87,hall=.34,void=.16)
    train(x,11.793,-17.36,travel=2.77,pan=-1.,near=.969,speed=1.37,hall=.273,void=.177,motor=1.16)
    passby(x,11.814,-18.54,.81,(.61,-.78),1.97,style='wide',hall=.24)
    rift(x,11.814,-26.41,1.31,size=1.33,pan=(.16,-.61))
    # The window absorbs the high harmonics. Same little bright pin at her temple.
    x.mark(14.,'车窗')
    weather(x,13.79,2.67,-32.81,'room',shape=[1.,.71,.59,.61,.89],hall=.27)
    for j,b in enumerate((14.51,16.,18.09,19.71)):
        passby(x,b,-31.36-j%2,.434,(-.49,.46),.83,style='cloth',hall=.34)
    jewels(x,15.76,-39.77,.91,pan=(.09,-.23))
    sheen(x,16.643,-40.77,1.446,pan=(-.36,.29),size=.963,hall=.47,void=.29)
    x.mark(20.,'跨索')
    passby(x,19.954,-23.63,.86,(.61,-.43),1.46,style='wide')
    weather(x,19.76,5.44,-30.23,'wind',shape=[.63,.81,1.,.79,.97,.73])
    flock(x,20.14,2.61,-34.32,15)
    for j in range(17):
        p=.82*(-1)**j
        b=20.11+.3666*j-.00291*j*j
        passby(x,b,-28.69+(j%3)*1.1,.313,(-.04,p),.79+.16*(j%4),style='edge',hall=.27)
    x.mark(26.,'震门')
    passby(x,25.871,-23.66,.971,(-.51,.47),1.31,style='wide')
    grating(x,25.93,-27.39,2.38,pan=(-.33,.27),size=1.26)
    chain(x,26.64,-28.31,1.93,pan=(.63,-.51),size=1.91)
    for j,b in enumerate((26.171,27.693,28.34,29.74,30.57,31.71)):
        p=.477*(-1)**j
        if j%2:passby(x,b,-26.32,.81,(p,-p),1.41,style='mud',hall=.38)
        else:thunder(x,b,-24.77+.91*j,p,d=2.31,near=.87,dt=.061)
    passby(x,32.739,-22.68,.86,(.47,-.03),1.84,style='wide')
    x.mark(33.,'撞钟')
    bronzewall(x,33.,-20.61)
    rift(x,33.,-25.41,1.34,1.94,pan=(.11,-.29),up=False)
    sheen(x,33.061,-31.87,1.76,pan=(-.43,.41),size=1.48,hall=.57,void=.41)
    for j in range(4):
        b=36.16+.967*j;p=-.47+.271*j
        passby(x,b-.11,-26.11-.43*j,.581,(.34,-.61),1.26-.117*j,style='edge',hall=.37)
        metal(x,b,-28.21-.74*j,p,size=1.06-.097*j,d=1.37,hall=.49,void=.23)
        jewels(x,b,-35.71-.43*j,d=.639,pan=(p,-p),hall=.34)
    x.mark(40.,'出水')
    weather(x,39.827,3.01,-31.76,'river',shape=[.87,1.,.71,.49,.13])
    weather(x,40.41,5.77,-33.41,'torch',shape=[.21,.37,.74,.93,1.,.64],pan=(-.36,.37))
    spray(x,41.,-29.31,p=(-.11,.31),d=.98,size=.837,kind='water')
    drop(x,41.47,-32.68,.11,size=.91,kind='water')
    sheen(x,41.23,-35.61,2.173,pan=(.27,-.43),size=.734)
    for j,b in enumerate((42.74,43.87,44.631,45.47,46.17,46.64,47.29)):
        p=.517*(-1)**j
        rustle(x,b,-34.41+1.3*(j%3),.57,(-.14,p),kind='silk',size=1.27)
        passby(x,b,-31.38+.81*j,.676,(-.077,p),1.03,style='light',hall=.39,void=.16)
    x.mark(48.,'城顶掠过')
    rift(x,48.,-24.81,1.569,1.27)
    weather(x,47.77,3.173,-28.68,'wind',shape=[.61,.94,.83,1.,.54],hall=.34)
    for j,b in enumerate((48.37,49.61,50.41,51.91,52.37,53.67)):
        p=.74*(-1)**j
        passby(x,b,-24.31-(j%3),.734,(.16*p,p),1.38,style='wide' if j%3==0 else 'edge',hall=.39)
        if j%3==0:thunder(x,b,-25.86,-.54*p,d=1.931,near=.93)
    x.mark(54.,'锁链回收')
    grating(x,54.06,-28.36,1.17,pan=(.34,-.09),size=1.24)
    chain(x,53.941,-24.06,1.019,pan=(-.73,.19),size=1.67,hall=.37,void=.11)
    chain(x,53.873,-26.23,1.317,pan=(.83,-.17),size=1.76,hall=.38,void=.162)
    x.mark(56.17,'扣合')
    for j,b in enumerate((56.17,57.61,58.51)):
        p=[.09,.31,-.14][j]
        metal(x,b,-20.67-1.13*j,p,size=2.173-.31*j,d=1.64-.27*j,hall=.476,void=.143)
        crush(x,b,-23.11-1.36*j,f0=72.73+11.*j,d=.713-.11*j,p=p,kind='iron',hall=.41,void=.21)
        passby(x,b-.094,-25.53,.489,(-p,p),1.43,style='mud',hall=.34)
    # The wind stops. There is time for two flaps of paper before the city exhales.
    x.mark(60.,'破印')
    sparks(x,59.91,-29.39,p=.31,d=.776,s=1.11)
    passby(x,59.969,-27.73,.673,(.09,-.31),.726,style='light',hall=.46,void=.19)
    sheen(x,60.,-33.17,2.13,pan=(.34,-.41),size=.76)
    for j,b in enumerate((60.41,62.13,63.61,64.77,65.67,67.36)):
        wing(x,b,-29.43-.78*j,pan=.23*(-1)**j,size=1.36-.07*j,hall=.36,void=.18)
    weather(x,63.67,4.54,-33.33,'wind',shape=[.27,.61,.92,1.,.71,.27],hall=.37)
    weather(x,66.,6.09,-30.83,'torch',shape=[.34,.96,.84,.51,.43,.79,.81],pan=(.42,-.43),hall=.31)
    x.mark(66.,'绸面聚合')
    for j,b in enumerate((66.17,67.13,68.14,68.89,69.51,70.43)):
        p=.54*(-1)**j
        passby(x,b,-28.93+.843*j,.747,(-p,p),1.17+.071*j,style='cloth',hall=.34)
        rustle(x,b,-32.91+.63*j,.613,(p,-p*.14),kind='sleeve',size=1.31+.13*j,hall=.39)
        if j%2:sparks(x,b,-32.51,p,d=.576,s=1.23)
    thunder(x,67.53,-26.74,.417,near=.746,d=1.64)
    thunder(x,68.49,-26.31,-.33,near=.81,d=1.61)
    passby(x,70.903,-20.36,.763,(-.33,.66),1.37,style='wide',hall=.37)
    rift(x,71.84,-26.29,1.3,1.17)
    x.mark(73.11,'眨眼')
    rustle(x,73.007,-27.47,.317,(-.17,.21),kind='fold',size=1.61)
    metal(x,73.104,-26.71,.19,size=1.47,d=1.493,hall=.47)
    sparks(x,73.11,-26.46,p=-.31,d=.717,s=1.34)
    x.mark(73.81,'吐息')
    brasscry(x,73.94,-18.56)
    for j,b in enumerate((74.,74.47,76.,76.47,79.49)):
        p=.51*(-1)**j
        if j%2==0:thunder(x,b,-26.91 if j!=4 else -23.41,p,dt=.063,d=1.676,near=.89)
        else:sparks(x,b,-32.16,p,d=.729,s=1.27)
    x.mark(80.,'两城')
    weather(x,79.44,6.93,-29.13,'wind',shape=[.61,.83,.91,.72,1.,.63,.26],hall=.37)
    weather(x,79.96,5.65,-32.83,'torch',shape=[.81,.91,.67,.62,.79,1.,.87],pan=(.66,-.61),hall=.32)
    weather(x,80.31,4.41,-35.67,'river',shape=[.81,.73,.51,.23,.11],pan=(-.46,.34),hall=.34)
    for j,b in enumerate((80.09,81.41,82.93,84.41,85.36,86.67,87.76,89.31)):
        p=.61*(-1)**j
        passby(x,b,-26.63-.61*(j%3),1.113,(-p,p),1.54+.17*(j%3),style='wide' if j%2==0 else 'cloth',hall=.37)
        if j%2:sparks(x,b,-31.71,p,d=.763,s=1.51)
    throat(x,87.36,-26.64,1.81,pan=(.37,-.31),size=.97,hard=.416)
    x.mark(90.02,'吐珠')
    rift(x,90.02,-23.77,1.49,size=1.37,pan=(.39,-.09))
    sheen(x,90.02,-31.21,2.117,pan=(-.31,.41),size=1.18,hall=.51,void=.31)
    spray(x,90.02,-24.63,p=(.17,-.49),d=1.674,size=2.894,kind='torch',hall=.49,void=.24)
    passby(x,93.74,-24.77,.97,(.31,-.58),1.64,style='wide',hall=.31)
    rift(x,95.957,-22.21,1.63,size=1.63)
    passby(x,95.83,-22.14,1.36,(-.23,.26),1.21,style='light',hall=.43,void=.27)
