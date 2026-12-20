"""Non-verbal sounds of the other shore: thunder, hung bronzes, gates, distant multitudes."""
from foley import *

def thunder(x,b,g,p=-.21,dt=.04,d=4.78,near=.62,hall=.41,void=.2):
    r=x.r;t=sec(d)
    # Several sheets of shock come in over different routes. A soft bass rumble outlasts the bolt.
    n=len(t);cloud=np.zeros((n,2),'f')
    for j,(delay_,cut,power) in enumerate(((0.,1.,1.),(.053,.77,.79),(.173,.56,.74),(.376,.48,.42),(.84,.39,.54),(1.415,.31,.38),(2.2,.38,.26))):
        delay_*=d/4.78
        s=t[:count(min(d-delay_,(1.08+.76*j)*d/4.78))]
        burst=r.standard_normal(len(s),dtype='f')
        tail=unit(filt(burst,25,95+17*cut),'rms')*np.exp(-s*(3.48-.38*j))
        tail+=unit(filt(burst,84,381*cut),'rms')*.86*np.exp(-s*4.3)
        tail+=unit(filt(burst,186,1470*cut),'rms')*near*1.04*np.exp(-s*7.6)
        tail+=unit(filt(burst,731,10321*near),'rms')*near**2*np.exp(-s*(23.+2*j))
        tail*=flow(r,s,.87,15.)*flow(r,s,.38,57.)
        paste(cloud,pan2(fade(tail,.0016,.24),r.uniform(-.75,.82),1.)*power,count(delay_))
    crack=stipple(r,min(1.5,d),135,231,1826,.16,.037,'paper')
    crack=unit(filt(crack,132,3671),'hit')*np.exp(-t[:len(crack),None]*6.8)*near
    paste(cloud,crack,0)
    cloud+=field(r,d,28,116)*(.78*flow(r,t,.76,3.86)*np.exp(-t*2.53/d))[:,None]
    cloud=np.tanh(.716*cloud)
    x.place(b,fade(cloud,.0027,d*.31),g,p,.05,hall,void,dt,mode='hit',width=1.32,voice=('thunder',))
    x.sub(b,32.18,min(6.,d/x.b),g-6.2,shape=[1.,.68,.26,.19,.07],level=.83,atk=.014,drift=2.1,dt=dt+.018)
def metal(x,b,g,p=.13,dt=0.,size=1.,d=1.67,hall=.37,void=.13,tone=1.):
    r=x.r
    k=int(r.choice([1,2,3,4,5,6,7,8,9,10,11,13,14]))
    x.perc(b,'metal_hit'+str(k),g-2.2,p,1./size*r.uniform(.84,1.15),dur=d,dt=dt,hall=hall,void=void,lp=12500)
    x.perc(b,'Anvil_Hit1_v2_Sum',g-7.46,p,.61/size,dur=d*.814,dt=dt+.0043,hall=hall,void=void)
    t=sec(d)
    main=r.uniform(259,376)/size*tone
    a=np.zeros_like(t)
    for w,amp,decay in [(1.,1.,1.),(1.36,.82,.69),(1.93,.569,.39),(2.36,.41,.73),(4.13,.34,.31),(4.414,.26,.61),(7.69,.18,.42),(11.71,.146,.19)]:
        f=main*w*r.uniform(.97,1.04)
        if f>=14000:continue
        a+=amp*np.sin(TAU*f*t.astype('d')+r.uniform(0.,TAU))*np.exp(-4*t/(d*decay))
    x.place(b,fade(a,.0014,d*.19),g-5.91,p,.12,hall,void,dt+.001,mode='hit',voice=('metal',))
def chain(x,b,g,d=1.7,pan=(-.58,.62),size=1.,dt=0.,hall=.45,void=.16,cres=True):
    r=x.r;n=max(6,int(d*15/size))
    for j,s in enumerate(np.linspace(0,1,n)):
        u=s**.74 if cres else s**1.28
        strength=s if cres else 1.-s
        v=g-12.+strength*10.41+r.uniform(-2.9,1.8)
        p=pan[0]+u*(pan[1]-pan[0])+r.uniform(-.08,.08)
        z=size*r.uniform(.72,1.34)
        if j%3==0:metal(x,b,v,p,dt+d*u,z,.58,hall,void)
        else:
            k=int(r.choice([1,3,4,6,7,8,9,10,11,13]))
            x.perc(b,'metal_hit'+str(k),v,p,1./z,dur=.57,dt=dt+d*u,hall=hall,void=void)
    y=stipple(r,d,267,351,3781,.74,.048,'glass')
    x.place(b,fade(filt(y,419,8210),.083,.046),g-3.17,pan,.27,hall,void,dt=dt,mode='hit',shape=[.22,.42,1.] if cres else [1.,.56,.21],voice=('chain',))
def grating(x,b,g,d=3.47,pan=.0,dt=0.,size=1.,kind='gate',hall=.39,void=.27):
    # Irregular stick-slip. The resonant body sounds different from each separate hinge.
    r=x.r;t=sec(d);u=t/d
    flux=changed(t,r,2.71)
    f=(54.3 if kind=='gate' else 122.1)/size
    rate=f*(.87+.43*np.sin(u*5.7)+.074*flux+.011*changed(t,r,17.))
    phase=np.cumsum(rate,dtype='d')/SR
    catch=np.exp(-np.mod(phase,1.)*16.).astype('f')
    catch-=np.mean(catch)
    catch*=flow(r,t,.47,13.5)
    creak=band(catch,f*2.6,3.1)+band(catch,f*4.2,5.)*.66+band(catch,f*9.21,8.13)*.42+band(catch,f*17.1,14.)*.21
    creak=unit(creak,'avg')
    y=field(r,d,27,151)*.87+field(r,d,130,481)*.46+field(r,d,470,1863)*.19
    y*=flow(r,t,.59,10.8)[:,None]
    y+=creak[:,None]*.69
    grit=stipple(r,d,235,119,1074,.87,.071,'grain')
    y+=unit(filt(grit,113,2571),'hit')*.53
    y*=flow(r,t,.44,2.68)[:,None]
    x.place(b,fade(y,min(.14,d*.091),d*.19),g,pan,.18,hall,void,dt,mode='avg',voice=('grating',))
def throat(x,b,g,d=2.69,pan=.0,dt=0.,size=1.,hall=.49,void=.31,hard=.68):
    # Two vibrating folds, a rumble one octave below and air through the mouth.
    r=x.r;t=sec(d);u=t/d
    v=smooth(u/.214)*smooth((1.-u)/.68)
    level=flow(r,t,.27,7.1)
    pitch=(41.+smooth(u/.17)*31.-smooth((u-.17)/.816)*47.+2.21*changed(t,r,4.5)+2.34*changed(t,r,17.2))/size
    p0=np.cumsum(pitch,dtype='d')/SR
    p1=np.cumsum(pitch*(.45+.061*changed(t,r,8.)),dtype='d')/SR
    def source(p):
        phi=np.mod(p,1.)
        return (np.exp(-phi*14.)-np.exp(-phi*49.)-.051).astype('f')
    fold=(source(p0)+.64*source(p1))*flow(r,t,.59,42.)
    source2=r.standard_normal(len(t),dtype='f')
    fold+=hard*.198*source2
    y=np.zeros_like(t)
    for f,q,gain in [(71,1.56,1.),(150,2.46,.72),(273,3.6,.61),(523,4.16,.49),(871,5.,.37),(1670,6.8,.24),(2290,5.4,.131)]:
        y+=gain*unit(band(fold,f/size,q),'rms')
    y=np.tanh(y*.9)*v*level
    y+=.57*np.sin(p1*TAU)*v
    x.place(b,fade(y,.019,.28),g,pan,.14,hall,void,dt,mode='avg',voice=('throat',))
    spray(x,b,g-5.89,p=pan,d=d*.74,size=size*1.76,kind='torch',hall=hall,void=void,dt=dt+.083)
def procession(x,b,g,d=3.2,count_=4,pan=(-.57,.54),dt=0.,step=.593,stone=True,hall=.36):
    r=x.r
    # The crowd walks out of phase. Followers keep falling behind the first walker.
    for i in range(count_):
        t0=r.uniform(.0,step)
        pace=step*r.uniform(.87,1.13)
        pos=r.uniform(*pan)
        for j,t in enumerate(np.arange(t0,d,pace)):
            t+=r.normal()*.026
            w=t/d
            gate=min(1.,w*6.,(1.-w)*5.)
            if gate<=.0:continue
            level=g+20*np.log10(gate)-r.uniform(1.,6.)-1.61*np.log2(i+1)
            p=pos*(.9-w*.38)+.06*(-1)**j
            s=sec(.18)
            q=field(r,.18,86,540,1)*np.exp(-s/.026)
            q+=np.sin(TAU*r.uniform(76,136)*s)*np.exp(-s/.031)
            q+=field(r,.18,1641,6130,1)*.47*np.exp(-s/.011)
            q+=field(r,.18,751,3620,1)*.32*np.exp(-abs(s-.083)/.026)
            x.place(b,fade(q,.0021,.034),level,p,.12,hall,.18,dt+t,mode='hit',voice=('procession',))
            if j%2==1 and i<2:
                rustle(x,b,level-5.43,.331,p,dt+t-.106,'sleeve',1.27,hall=.31)
def crowd(x,b,g,d=6.1,pan=.0,dt=0.,hall=.47,void=.28,shape=(.41,.94,1.,.61)):
    # Inaudible syllables. Clusters of formants with independent amplitudes and rests.
    t=sec(d);r=x.r
    y=np.zeros((len(t),2),'f')
    for j in range(16):
        w=r.uniform(.77,1.13)*(1.46 if j%3==1 else 1.)
        f=r.uniform(114.,174.)*w*(1.+.117*changed(t,r,3.17)+.019*changed(t,r,8.9))
        p=np.cumsum(f,dtype='d')/SR
        v=source=(np.exp(-np.mod(p,1.)*17.)-.041).astype('f')+r.standard_normal(len(t),dtype='f')*.142
        y1=unit(band(v,r.uniform(291,784)*w,4.),'rms')+unit(band(v,r.uniform(817,1813)*w,6.4),'rms')*.41
        y1+=unit(band(v,r.uniform(2207,3389),4.41),'rms')*.22
        y1*=sat(.41+changed(t,r,4.06)*.74)*sat(.41+changed(t,r,1.93)*.91)
        y+=pan2(y1,r.uniform(-.76,.76),1.)
    x.place(b,fade(filt(y,161,3173),.36,.41),g,pan,.08,hall,void,dt,shape=shape,far=.37,voice=('crowd',))
def jewels(x,b,g,d=1.2,pan=(-.27,.36),dt=0.,hall=.27,void=.18):
    # Porcelain, jade and brass. Pairs of suspended beads tick with tiny secondary rebounds.
    r=x.r
    for j in range(max(3,int(d*7.5))):
        a=r.uniform(.0,1.)
        f=r.choice([1356.,1568.,2184.,2441.,2740.,3521.,3760.])*r.uniform(.976,1.024)
        t=sec(.171)
        tone=np.sin(TAU*f*t)*.86+np.sin(TAU*f*t*1.573)*.71+np.sin(TAU*f*t*2.134)*.4
        tone+=.48*r.standard_normal(len(t),dtype='f')
        tone*=np.exp(-t*r.uniform(82.,221.))
        tone=delay(tone,r.uniform(.041,.086),r.uniform(.21,.49),1)
        level=g+r.uniform(-6.91,.93)
        pan_=pan[0]+a*(pan[1]-pan[0])
        x.place(b,fade(tone,.0006,.016),level,pan_,.073,hall,void,dt+a*d,mode='hit',voice=('jewels',))
def soil(x,b,g,d=1.2,pan=(-.41,.47),dt=0.,speed=1.,hall=.24):
    r=x.r
    bed=stipple(r,d,134,72,932,.69,.061,'grain')
    body=unit(filt(bed,97,1688),'hit')
    sand=stipple(r,d,473,675,5320,.34,.029,'paper')
    grit=unit(filt(sand,510,6730),'hit')
    bark=stipple(r,d,13,213,872,.41,.067,'glass')
    bark=unit(filt(bark,133,1147),'hit')
    t=sec(d)
    motion=flow(r,t,.68,5.)
    y=(body+.51*grit+.67*bark)*motion[:,None]
    y+=field(r,d,49,216)*.37*(.15+.71*flow(r,t,.77,8.))[:,None]
    y=pitch(y,speed)
    x.place(b,fade(y,.031,d*.27),g,pan,.14,hall,.11,dt,mode='hit',voice=('soil',))
