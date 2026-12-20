"""望乡. Let a clock carry the sound of the room into the mirror. The grain has one sonic fingerprint."""
from beyond import *

def play(x):
    r=x.r
    weather(x,-.56,16.39,-42.13,'wind',shape=[.09,.56,.76,.94,.76,.43],hall=.33)
    weather(x,.0,8.31,-42.94,'river',shape=[.21,.93,.71,.24],hall=.36)
    wing(x,1.31,-38.21,.17,size=1.69,hall=.56,void=.51)
    wing(x,4.41,-40.73,.31,size=1.31,hall=.54,void=.47)
    weather(x,2.24,13.4,-37.1,'deep',shape=[.11,.49,.67,1.,.74,.41,.09],hall=.39)
    x.perc(3.78,'gong_scrape_1',-45.06,(-.39,.21),.49,dur=6.36,lp=1310,hall=.81,void=.39)
    rustle(x,7.67,-40.43,1.34,.16,kind='sleeve',size=1.34,hall=.32)
    rustle(x,10.41,-40.81,.91,(-.31,.09),kind='silk',size=1.21)
    x.perc(14.62,'fx3_short_r02_main',-41.29,-.29,1.212,dur=1.66,lp=7610,hall=.53,void=.29)
    passby(x,16.211,-36.78,2.34,(-.31,.41),1.39,style='mud',hall=.57,void=.31)
    # Match the clock to the same 1 Hz beat on the other side.
    for i in range(18):
        t0=14.38+i
        lev=np.interp(i,[0,2,5,8,10,13,16,17],[-48.,-41.,-37.,-41.,-45.,-43.,-38.,-47.])
        tick(x,t0/x.b,lev-i%2*1.17,i,p=-.39)
    weather(x,16.71,15.07,-43.66,'room',shape=[.21,.94,.71,.39,.21,.83,.76,.19])
    weather(x,17.71,5.91,-42.51,'roof',shape=[.24,.91,.71,.21],pan=.16)
    passby(x,18.91,-34.61,1.31,(-.14,.16),.74,style='light',hall=.61,void=.48)
    sheen(x,18.96,-42.24,1.76,pan=(.31,-.12),size=1.14)
    rustle(x,20.16,-36.7,1.21,(-.39,-.13),kind='sleeve',size=1.43)
    wing(x,22.31,-34.41,.17,size=1.43)
    wing(x,23.68,-35.01,(.16,-.19),size=1.34)
    wing(x,25.12,-36.47,.06,size=1.13)
    rustle(x,25.67,-36.04,.57,.11,kind='silk',size=.87)
    x.mark(26.134,'纸鹤落在掌心')
    rustle(x,26.126,-35.76,.252,.061,-.083,'fold',size=.81)
    rustle(x,27.7,-39.91,.79,-.24,kind='sleeve',size=1.43)
    weather(x,28.,8.04,-42.33,'deep',shape=[.21,.47,.61,.34])
    rustle(x,29.79,-42.33,.64,-.37,kind='silk',size=1.19)
    x.note(30.73,'cup','D5',1.87,-43.37,v=.14,pan=.21,hall=.62,void=.43)
    # The only organic sound in the silence is the familiar little fall of one grain, reversed.
    a=stipple(r,.66,38,1243,3129,.47,.026,'grain')
    a=unit(filt(a,1210,4319),'hit')
    x.place(34.182,fade(a,.193,.12),-41.3,(-.31,.13),.11,.43,.38,-.219,mode='hit',shape=[.31,.81,1.,.16])
    x.mark(34.31,'起浮')
    sheen(x,34.31,-37.49,2.67,pan=(-.41,.19),size=1.49,hall=.54,void=.38)
    passby(x,37.33,-30.91,1.48,(-.29,.21),.94,style='light',hall=.54,void=.31)
    x.mark(37.33,'穿镜')
    sheen(x,37.37,-36.42,2.23,pan=(.48,-.39),size=1.18)
    rustle(x,40.11,-40.73,.83,-.31,kind='sleeve',size=1.46)
    passby(x,41.26,-37.48,.78,(.24,-.23),.81,style='air',hall=.35)
    x.mark(42.,'新米落瓷，接开场')
    grain(x,42.,-28.9,p=.0,hero=True)
    # Sprouting is not an explosion. The pressure grows with the lengthening roots.
    grating(x,42.39,-37.29,d=1.82,pan=(-.37,.33),size=1.37,kind='ground',hall=.24)
    for j in range(5):
        q=stipple(r,.66,77+j*19,121,782,.19,.031,'grain')
        x.place(42.37+j*.581,fade(filt(q,122,2231),.119,.24),-37.23+j*.98,(.39*(-1)**j,-.51*(-1)**j),.16,.27,.18,mode='hit')
    weather(x,42.52,4.97,-33.39,'leaves',shape=[.09,.24,.47,.68,.84,1.18],hall=.24)
    weather(x,42.49,5.27,-28.89,'deep',shape=[.06,.27,.42,.68,.91,1.],hall=.36)
    sheen(x,44.06,-33.87,d=3.51,pan=(-.61,.59),size=.91,hall=.47,void=.57)
    rift(x,47.99,-25.16,2.99,1.68,pan=(.074,-.11))
    passby(x,47.88,-26.04,1.08,(-.27,.36),1.33,style='light',hall=.51,void=.43)
