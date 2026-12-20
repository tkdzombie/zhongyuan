"""酆都. Ferries, tall eaves and three bronze bells. Timestamps derive from the same pole transform as barge.h."""
from beyond import *
def oars():
    t=np.arange(171.,184.,1/2400)
    a=(t+.873)*2.513
    h=np.sin(a)
    arm=np.column_stack([h*.0-.69,.65+.079*h,.313+.543*h])
    hand=np.column_stack([.181+h*.024,1.191+.042*h,.413+.093*np.cos(a)])
    p=hand-arm/np.linalg.norm(arm,axis=1)[:,None]*2.956
    roll=.0164*np.sin((t-10.39)*1.571+.41)
    tilt=.018*np.sin((t-10.39)*1.849+np.pi-.066*np.sin(.189*(t-175.)+.741))
    y=p[:,1]*1.103+.483+.627*(4.271/7.037)**3.89+roll*(.403+1.103*(p[:,0]-.124*p[:,2]))-tilt*(4.271+1.103*(p[:,2]+.124*p[:,0]))+.026*np.sin((t-10.39)*2.494+(54.31-2.291*(t-175.))*.375)
    return [((t[k]-160)*1.6,y[k+1]<0) for k in np.nonzero(np.diff(y<0))[0]]
def play(x):
    r=x.r
    weather(x,-.18,8.69,-30.16,'wind',shape=[.94,.87,.72,.49,.58],hall=.24)
    passby(x,.17,-25.93,1.69,(-.19,.38),1.62,lift=.26,style='wide')
    thunder(x,.19,-25.03,p=-.29,near=.39,d=5.13)
    x.perc(.17,'gong_roll_medium_ff',-37.1,(-.37,.61),.71,dur=6.91,hall=.54,void=.39,lp=4760)
    crowd(x,6.03,-38.1,4.31,pan=(.11,-.26),hall=.61,void=.42)
    passby(x,11.95,-23.43,.726,(-.14,-.81),.83,style='edge')
    weather(x,12.,3.86,-32.1,'wind',shape=[.71,.54,.91,.49],hall=.28)
    for j in range(5):
        b=12.43+j*.87
        passby(x,b,-29.9+r.uniform(-1.11,1.16),.58,(.19,-.72),1.411,style='cloth')
        if j in (0,2,3):x.perc(b+.07,'fx1_short_r0'+str(j+1)+'_main',-36.12-j*.36,-.61+j*.25,.6+j*.053,hall=.52,void=.39)
    rustle(x,16.77,-31.,.79,(-.62,.28),kind='pages',size=1.61,hall=.37)
    passby(x,17.86,-28.78,1.076,(.45,-.26),1.46,style='mud')
    weather(x,17.55,13.71,-33.41,'river',shape=[.51,1.,.88,.77,.83,.57,.41],hall=.28)
    weather(x,17.92,8.8,-38.69,'wind',shape=[.71,.86,.41,.67])
    spray(x,18.,-31.1,(-.57,.33),d=2.07,size=1.15,kind='wash',hall=.29)
    for i,(b,inside) in enumerate(oars()):
        g=-29.67 if 23.5<b<31.5 else -33.19
        pan=np.interp(b,[18,23,27,31,37],[.53,.27,-.18,-.56,-.66])
        if inside:
            x.mark(b,'桨入水')
            spray(x,b,g,(pan*.63,pan),d=.58,size=1.21,kind='water',hall=.26)
            spray(x,b,g-1.87,(pan,pan+.12),d=1.28,size=1.41,kind='wash',hall=.23,dt=.013)
            grating(x,b,g-9.84,d=.631,pan=-.14,size=.87,kind='wood',dt=.246,hall=.21,void=.12)
            x.drum(b,g-6.49,'lo',pan=-.37,tun=.66,dt=.018)
        else:
            x.mark(b,'桨出水')
            spray(x,b,g-2.38,(pan,pan*.71),d=.463,size=.841,kind='spray',hall=.19)
            for j in range(4):
                drop(x,b,g-6.39-r.random()*3.,p=pan+r.uniform(-.21,.21),kind='water',dt=.046+j*r.uniform(.06,.108),size=r.uniform(.61,1.31),hall=.26)
    rustle(x,22.91,-34.37,.72,-.31,kind='silk',size=1.36)
    rustle(x,24.22,-31.37,.67,.07,kind='sleeve')
    rustle(x,27.91,-30.4,.83,(.26,-.11),kind='silk')
    rustle(x,31.26,-34.91,.63,.16,kind='sleeve')
    weather(x,31.86,3.98,-40.63,'torch',shape=[.49,.93,1.,.57],pan=-.26)
    rustle(x,32.18,-34.86,.81,-.37,kind='fold')
    chain(x,33.36,-39.03,d=.33,pan=(.28,-.17),size=.61,hall=.32)
    x.perc(35.21,'fx2_short_r02_main',-38.41,.363,.664,hall=.53,void=.31)
    rustle(x,36.13,-34.14,.673,.22,kind='fold')
    passby(x,37.94,-24.51,1.21,(.44,-.39),1.391,style='wide')
    weather(x,37.47,8.1,-33.9,'wind',shape=[.59,.98,.81,.61,.64],hall=.28)
    crowd(x,39.,-34.14,7.086,pan=(.22,-.17),hall=.51,void=.41)
    passby(x,40.26,-30.24,1.06,(.31,-.44),1.29,style='light')
    x.perc(41.61,'gong_hit_p_2',-34.83,-.29,.841,dur=4.16,hall=.51,void=.31,lp=6740)
    passby(x,44.04,-27.02,.931,(.37,-.28),1.41,style='wide')
    procession(x,44.,-32.22,3.99,6,step=.61,hall=.48)
    rustle(x,46.33,-35.3,.487,(-.07,.48),kind='sleeve',size=1.17)
    rustle(x,47.87,-33.57,.51,-.36,kind='silk')
    rustle(x,49.23,-34.72,.483,.37,kind='sleeve')
    passby(x,49.91,-27.84,.617,(.39,-.27),.86,style='edge')
    weather(x,49.81,4.48,-36.41,'wind',shape=[.21,.86,.28,1.27],hall=.31)
    for j,b in enumerate((51.,53.,55.)):
        p=.17-j*.13
        x.perc(b,'fx3_short_r0'+str(j+1)+'_main',-30.87+j*.61,p,[.603,.604,.601][j],dur=2.911,hall=.46,void=.29,lp=9620)
        x.perc(b,'metal_hit7',-37.26+j*.63,p,1.31,dt=-.006,hall=.41,lp=7940)
        chain(x,b+.06,-41.15+j*.73,d=.337,pan=(p+.094,p-.11),size=.72,hall=.34,cres=False)
    wing(x,54.87,-29.47,(-.56,.76),size=1.26)
    passby(x,55.69,-25.4,.62,(-.61,.73),.713,style='light')
    passby(x,56.271,-23.327,.83,(-.47,.56),1.31,style='wide')
    weather(x,55.986,5.47,-28.83,'wind',shape=[.64,.81,.74,1.23],hall=.23)
    thunder(x,56.43,-28.83,p=-.36,near=.39,d=3.64)
    for j in range(6):
        b=56.73+j*1.26
        side=.81*(-1)**j
        passby(x,b,-28.36+r.uniform(-1.,1.),.587,(.16*side,side),1.14,style='cloth')
    rift(x,63.94,-24.43,1.47,1.41)
