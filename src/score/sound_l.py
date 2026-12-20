"""留一双筷. Morning outside the window, a clock at a constant one hertz, and the one grain."""
from sound_k import softwing
from beyond import *

def firstbirds(x,b,g,p,voice=1.,dt=0.):
    # Fragments of a trill down the lane, heard only in the early-morning shots.
    r=x.r; d=r.uniform(.467,.793); t=sec(d)
    a=np.zeros_like(t)
    for j in range(r.integers(2,5)):
        h=r.uniform(.059,.146); u=sec(h)
        f=curve(u/h,[(0.,2110.),(.17,2190.),(.36,2880.),(.51,2910.),(.77,2470.),(1.,1360.)])
        f*=voice*r.uniform(.87,1.16)*(1.+.043*changed(u,r,73.))
        ph=np.cumsum(f,dtype='d')*TAU/SR
        y=np.sin(ph)+.18*np.sin(2.01*ph)+.09*r.standard_normal(len(u))
        k=j*.16+r.uniform(0.,.041)
        paste(a,fade(y,h*.37,h*.39)*r.uniform(.23,1.),count(k))
    x.place(b,fade(filt(a,700,4960),.014,.057),g,p,.176,.49,.12,dt,mode='hit',early=(.146,.19),far=.19,voice=('firstbirds',))
def play(x):
    x.mark(.0,'天光')
    weather(x,-.41,8.81,-36.04,'wind',shape=[.61,.93,.71,.83,1.,.64,.41,.19])
    weather(x,-.07,7.613,-37.37,'lane',shape=[.41,.76,.81,.79,.67,.39,.12])
    weather(x,4.17,6.71,-38.74,'leaves',shape=[.18,.71,.81,1.,.47,.24,.13,.06],pan=(-.41,.33))
    x.mark(1.81,'早班车')
    train(x,1.81,-25.71,travel=4.17,pan=1.,near=.774,speed=.97,hall=.13,void=.017,motor=1.023)
    passby(x,1.854,-27.19,.934,(-.13,.51),1.31,style='wide')
    for j,b in enumerate((.47,1.38,2.27,3.163,4.06,4.96,5.86,6.74,7.63,8.54,9.41,10.32,11.21,12.09,12.986,13.91,14.77,15.64)):
        g=-35.71+(.83 if j<7 else 2.41 if j<13 else 1.74)
        if j>14:g-=(j-14)*1.07
        softwing(x,b,g,pan=.217*np.sin(j*1.13),size=1.077+.091*np.cos(j*2.09),hall=.197 if j<11 else .079)
    for j,b in enumerate((4.13,5.81,6.47,8.67,9.67,11.71,13.34,18.41,19.57,23.37,25.31,28.67,31.51,33.71)):
        p=(-1)**j*(.39+.071*(j%4))
        firstbirds(x,b,-43.77-(j%2)*1.91+(2.31 if j<6 else -.81),p,voice=.83+.117*(j%3))
    passby(x,6.04,-30.71,1.273,(.41,-.34),1.24,style='cloth')
    x.mark(10.21,'风入窗')
    passby(x,10.201,-29.84,.87,(-.28,.24),1.21,style='cloth',hall=.12)
    rustle(x,10.161,-34.21,1.469,(.39,-.13),dt=-.281,kind='sleeve',size=1.19,hall=.093)
    weather(x,9.87,22.07,-39.74,'room',shape=[.51,.73,.81,1.,.74,.81,.94,.79,.61,.11],hall=.044)
    # Same quartz clock as A. Its phase has advanced by exactly 440 seconds.
    for i in range(9,30):
        t=i+.38
        v=-41.21 if i<12 else -43.36 if i<15 else -39.13 if i<24 else -41.07 if i<26 else -37.31
        tick(x,t/x.b,v-(i%2)*1.61,440+i,p=-.38)
    x.mark(16.,'落在米上')
    rustle(x,15.97,-35.81,.367,(-.071,.11),dt=-.013,kind='fold',size=.97,hall=.081)
    grain(x,16.,-34.47,p=.11,dt=.067,hero=False,number=11)
    rustle(x,16.49,-40.23,.174,.09,kind='silk',size=.761,hall=.117)
    x.mark(17.,'米归碗')
    grain(x,17.,-29.0,p=.0,hero=True)
    rustle(x,18.77,-42.87,.764,(.09,.17),kind='silk',size=1.37,hall=.071)
    weather(x,19.41,11.63,-44.71,'leaves',shape=[.17,.74,.83,.61,.94,.67,.33,.11],pan=-.43,hall=.21)
    # A distant pass. The grandparents' room stays still.
    train(x,24.41,-39.48,travel=4.93,pan=-1.,near=.113,speed=.81,hall=.19,void=.073,motor=.91)
    x.mark(27.,'簪子还在')
    jewels(x,26.936,-42.27,.94,pan=(-.31,-.16),hall=.21,void=.13)
    rustle(x,31.89,-44.73,1.671,(.21,-.07),kind='sleeve',size=1.36,hall=.09)
    x.mark(36.,'铜印 · 红点')
    passby(x,36.147,-31.11,1.56,(-.31,.19),1.73,style='mud',hall=.39)
    weather(x,35.71,9.984,-36.27,'river',shape=[.11,.57,.79,.47,.62,.71,.63,.71,1.,.71,.21],hall=.27)
    sheen(x,36.41,-38.77,1.64,(.09,-.47),size=1.21,hall=.53,void=.29)
    x.mark(39.,'金字齐明')
    passby(x,38.96,-29.41,2.13,(-.49,.47),.96,style='light',hall=.47,void=.29)
    x.perc(39.123,'fx3_short_r03_main',-38.14,(-.51,.34),.91,dur=2.61,hall=.57,void=.41,lp=6910)
    x.mark(42.19,'印章')
    x.drum(42.19,-32.87,'lo',pan=.31,tun=.66,hall=.46,void=.13)
    jewels(x,42.16,-40.71,1.14,pan=(.11,.41),hall=.47,void=.24)
    weather(x,44.81,2.576,-41.31,'torch',shape=[.36,.86,.77,.63,.091],pan=.031,hall=.14)
    rustle(x,45.11,-41.24,.411,(.0,.11),kind='silk',size=1.31)
    x.mark(46.,'灯上一滴水')
    drop(x,46.,-27.87,p=.16,size=1.43,kind='water',hall=.47,void=.31)
    drop(x,46.,-35.71,p=-.17,dt=.043,size=.846,kind='water',hall=.27,void=.19)
