"""Procedural sound design. All public event positions are picture beats, lengths in seconds."""
from stage import *
def field(rng,d,hp,lp,channels=2):
    x=rng.standard_normal((count(d),channels),dtype='f')
    x=unit(filt(x,hp,lp),'rms')
    return x if channels>1 else x[:,0]
def stipple(rng,d,density,lo,hi,depth=1.,life=.025,kind='grain',channels=2):
    # Many small, pitched transients. An exponential inter-arrival distribution,
    # rather than quantising rain, ash or cloth to a musical pulse.
    n=count(d);x=np.zeros((n,channels),'f')
    number=rng.poisson(density*d)
    if not number:return x
    t=sec(life)
    for i0 in range(0,number,320):
        m=min(number-i0,320)
        place=rng.integers(0,n,size=m)
        pitch=np.exp(rng.uniform(np.log(lo),np.log(hi),(m,1))).astype('f')
        age=t[None,:]*rng.uniform(.76,1.31,(m,1)).astype('f')
        length=age/life
        ph=TAU*age*pitch
        if kind=='rain':
            a=np.sin(ph*(1.+.46*length))+.45*np.sin(ph*1.611)
            y=(.35*a+.51*rng.standard_normal(ph.shape,dtype='f'))*np.exp(-length*7.2)
        elif kind=='glass':
            a=np.sin(ph)+.47*np.sin(1.946*ph)+.255*np.sin(3.14*ph)
            y=a*np.exp(-length*5.9)+rng.standard_normal(ph.shape,dtype='f')*np.exp(-length*17)*.65
        elif kind=='paper':
            y=(rng.standard_normal(ph.shape,dtype='f')+.31*np.sin(ph))*(np.exp(-length*12)+.17*np.exp(-length*5.))
        elif kind=='water':
            y=np.sin(ph*(1.+.209*(1.-np.exp(-38*age))))*np.exp(-length*6.6)+.2*rng.standard_normal(ph.shape,dtype='f')*np.exp(-length*18.)
        else:
            y=(np.sin(ph*(1.-.04*length))+.57*np.sin(2.25*ph))*(np.exp(-length*7)+.24*np.exp(-length*18))
            y+=rng.standard_normal(ph.shape,dtype='f')*.47*np.exp(-length*13)
        y*=smooth(length*.99*42)
        y*=rng.uniform(0.,1.,(m,1))**(2.+depth*2.1)
        p=rng.uniform(-.95,.95,m)*PI*.25+PI*.25
        vols=np.stack((np.cos(p),np.sin(p)),1).astype('f') if channels==2 else np.ones((m,1),'f')
        for k,j in enumerate(place):
            take=min(len(t),n-j)
            x[j:j+take]+=y[k,:take,None]*vols[k]
    return x
def flow(r,t,amp=.23,rate=1):
    return np.maximum(.09,1.+amp*(changed(t,r,rate)*.72+changed(t,r,rate*2.32)*.28+changed(t,r,rate*7.44)*.18))
def weather(x,b,d,g,kind='roof',shape=1.,pan=0.,dt=0.,hall=.09):
    r=x.r;t=sec(d)
    def f(h,l,rate,amt=.22):
        a=field(r,d,h,l)
        p=flow(r,t,amt,rate)
        return a*p[:,None]
    if kind in ('rain','roof','lane'):
        close=kind=='roof'
        y=f(113,632,.92,.21)*.48+f(390,2590,.51,.18)*.52+f(2050,9520,1.1,.275)*(.30 if close else .59)
        taps=stipple(r,d,62 if close else 35,830,3920,.54,.032,'rain')
        y+=unit(filt(taps,440,8200),'rms')*(.32 if close else .211)
        if close:
            drops=stipple(r,d,5.8,436,1396,.71,.069,'glass')
            y+=unit(filt(drops,257,3950),'rms')*.166
        y+=f(56,186,.27,.38)*(.36 if close else .61)
        y=filt(y,59,6400 if close else 12700)
    elif kind=='wind':
        y=f(34,146,.61,.56)+f(94,442,.43,.44)*.69+f(472,1081,.36,.43)*.22+f(1260,4409,.67,.65)*.13
    elif kind=='deep':
        y=f(25,71,.38,.43)+f(62,139,.57,.45)*.47+f(152,360,.71,.44)*.24+f(410,1300,.39,.69)*.089
    elif kind in ('river','sea','fall','submerged'):
        y=f(41,188,.56,.63)+f(180,514,.76,.54)*.47+f(350,2580,.84,.59)*.252
        foam=f(1780,6400,1.38,.76)
        taps=stipple(r,d,102,172,1650,.44,.048,'water')
        y+=unit(filt(taps,173,4560),'rms')*(.26 if kind=='river' else .19)
        y+=foam*(.135 if kind=='river' else .26)
        if kind=='submerged':y=filt(y,28,677,3)
        elif kind=='fall':y+=f(604,7730,1.26,.26)*.56
    elif kind=='torch':
        y=f(56,280,2.85,.77)+.47*f(386,1590,1.47,.72)+.25*f(1300,8030,3.85,.83)
        y+=unit(filt(stipple(r,d,32,475,6120,.95,.023,'paper'),187,9790),'rms')*.5
    elif kind=='room':
        y=f(54,253,.39,.12)+.36*f(246,811,.74,.27)+.154*f(1570,6120,.55,.249)
        y+=.138*np.sin(100.*TAU*t.astype('d'))[:,None]
    elif kind=='leaves':
        y=f(410,1390,3.71,.59)*.73+f(1360,7940,5.79,.87)*.44
        y+=.39*unit(filt(stipple(r,d,153,1310,7780,.93,.014,'paper'),560,8300),'rms')
    else:raise ValueError(kind)
    fade(y,min(.31,d*.29),min(.56,d*.22))
    x.place(b,y,g,pan,.05,hall,.0,dt=dt,mode='avg',shape=shape,width=1.07,voice=('weather',kind))
def passby(x,b,g,d=.9,pan=(-.78,.68),weight=1.,lift=0.,dt=0.,center=.52,style='air',hall=.18,void=.03):
    t=sec(d);r=x.r
    u=(t/d-center)
    v=u/.14
    rate=1.-.35*v/np.sqrt(1.+v*v)
    f=1/max(.21,weight)
    stylepars={'air':(.7,1.,.32,.067),'wide':(1.,.75,.36,.23),'cloth':(.26,.83,.58,.11),'edge':(.18,.79,.81,.32),'mud':(1.,.68,.12,.12),'light':(.15,.44,.64,.64),'spark':(.07,.33,.8,.4)}
    vol=stylepars[style]
    y=np.zeros((len(t),2),'f')
    for k,(lo,hi,peak,scale_) in enumerate([(33,126,.06,.21),(118,548,.0,.156),(423,2060,-.009,.119),(2100,8420,-.017,.068)]):
        wind=unit(field(r,d,max(24,lo*f),min(16500,hi*f)),'rms')
        env=(1.+((u-peak)/scale_)**2)**(-1.21)*flow(r,t,.17+.081*k,3.95)
        y+=wind*(env*vol[k])[:,None]
    if style in ('edge','wide','light','mud'):
        freq=(208 if style!='light' else 1403)*f*rate
        phase=np.cumsum(freq,dtype='d')*TAU/SR
        voice=(np.sin(phase)+.55*np.sin(phase*1.018)+.26*np.sin(phase*1.6))
        y+=(voice*(.16 if style!='light' else .105)/(1+(u/.15)**2))[:,None]
    if style in ('cloth','edge','spark'):
        taps=stipple(r,d,258,1816,5740,.41,.021,'paper')
        y+=unit(filt(taps,830,10040),'hit')*(.5/(1+(u/.138)**2))[:,None]
    if lift:y+=((1./(1.+(u/.27)**2))*osc((71./weight)*rate)*lift)[:,None]
    fade(y,d*.21,d*.26)
    x.place(b,y,g,pan,.16,hall,void,dt-d*center,mode='hit',voice=('passby',center,style,weight))
def drop(x,b,g,p=.12,dt=0.,size=1.,kind='glass',hall=.19,void=.03):
    r=x.r;d=.39*size;t=sec(d)/size
    freq=r.uniform(763,1310)
    noise=r.standard_normal(len(t),dtype='f')
    if kind=='glass':
        y=.61*np.sin(TAU*freq*t)*np.exp(-t*53)+.49*np.sin(TAU*freq*2.128*t)*np.exp(-t*94)
        y+=.67*noise*np.exp(-t*183)
        y+=.27*np.sin(TAU*340*t)*np.exp(-t*48)
        y+=.18*noise*np.exp(-abs(t-.021)*123)
    elif kind=='water':
        freq*=r.uniform(.51,.92)
        y=.71*noise*np.exp(-t*182)+.29*noise*np.exp(-abs(t-.017)*76)
        for j in range(3):
            clock=np.maximum(0.,t-[.038,.101,.13][j])
            f=freq*[1.,1.72,2.51][j]
            y+=np.sin(clock*TAU*f*(1.+.116*(1.-np.exp(-clock*21))))*np.exp(-clock*(36+j*13))*smooth(clock/.003)*(.69/(1+j))
    else:
        y=noise*np.exp(-t*219)+.54*np.sin(TAU*freq*.48*t)*np.exp(-t*64)
    y=filt(y,91/size,8900/size)
    x.place(b,fade(y,.00092,.037),g,p,.19,hall,void,dt,mode='hit',voice=('drop',kind))
def rustle(x,b,g,d=.42,p=0.,dt=0.,kind='silk',size=1.,hall=.19,void=.03):
    r=x.r;t=sec(d);u=t/d
    if kind=='silk':a,h,l,n=.24,440,5430,196
    elif kind=='fold':a,h,l,n=.74,790,9730,327
    elif kind=='pages':a,h,l,n=.97,540,9790,561
    elif kind=='sleeve':a,h,l,n=.16,208,1990,91
    else:raise ValueError(kind)
    env=(.56*np.exp(-((u-.27)/.137)**2)+.48*np.exp(-((u-.587)/.29)**2)+.38*np.exp(-((u-.78)/.081)**2))*flow(r,t,.65,17)
    bed=field(r,d,h/size,l/size)*env[:,None]
    taps=stipple(r,d,n,1390,9000,.85,.026,'paper')
    y=bed+unit(filt(taps,740/size,l/size),'rms')*a*env[:,None]
    y+=field(r,d,181/size,650/size)*.43*env[:,None]
    x.place(b,fade(y,d*.07,d*.22),g,p,.1,hall,void,dt,mode='hit',width=.64,voice=('rustle',kind))
def grain(x,b,g,p=.09,dt=0.,hero=True,number=33):
    # One seed in A, G and L has exactly the same core sound.
    r=np.random.default_rng(71015) if hero else x.r
    d=.86;t=sec(d);a=np.zeros((len(t),2),'f')
    if hero:
        for delay_,a0,f0 in [(0.,1.,1739),(.1749,.325,2014),(.3498,.103,2281)]:
            y=sec(.18)
            s=r.standard_normal(len(y),dtype='f')*np.exp(-y*611)*1.84
            for f,w in ((f0,.72),(f0*1.563,.46),(520,.38),(3437,.34)):
                s+=np.sin(y*TAU*f)*np.exp(-y*546)*w
            paste(a,stereo(fade(s,.0003,.02))*a0,count(delay_))
        ring=bronze(r,'D6',.786,'cup',.14)
        paste(a,stereo(unit(ring,'hit'))*.006,count(.004))
    else:
        q=stipple(r,.277,number*1.38/.277,2350,8500,.13,.014,'paper')
        y=unit(filt(q,865,9730),'hit')
        s=sec(.277);n=field(r,.277,521,6807)
        y=y*.87+.196*n*np.exp(-abs(s[:,None]-.115)*16.)
        lumps=unit(filt(stipple(r,.277,83,155,741,.3,.026,'grain'),128,1680),'hit')
        y+=.54*lumps
        paste(a,y,0)
        paste(a,y*.12,count(.171))
    x.place(b,fade(filt(a,338,10500),.00025,.063),g,p,.29,.22 if hero else .128,.12 if hero else .02,dt=dt if hero else dt-.073,mode='hit',voice=('grain',hero))
def tick(x,b,g,index,dt=0.,p=-.38):
    r=np.random.default_rng(184+index%3)
    t=sec(.212);speed=1.14 if index%2 else .89
    q=t*speed
    s=.41*np.sin(TAU*2931*q)*np.exp(-q*87)+.32*np.sin(TAU*1607*q)*np.exp(-q*74)
    s+=r.standard_normal(len(t),dtype='f')*np.exp(-q*159)
    s+=np.sin(TAU*841*q)*np.exp(-q*101)
    s+=r.standard_normal(len(t),dtype='f')*.23*np.exp(-abs(q-.032)*291)
    x.place(b,fade(filt(s,430,5390),.0002,.008),g,p,.23,.05,0,dt=dt,mode='hit',voice=('tick',))
def train(x,b,g,travel=4.7,pan=1.,near=.82,dt=0.,speed=1.,hall=.16,void=.028,ghost=0.,motor=1.):
    # Rail joints excite three discrete wheel resonances. Doppler follows the real closest pass.
    r=x.r;lead=travel*.43;d=travel+lead+1.25
    t=sec(d);u=t-lead
    radius=.16+.73*(1.-near)
    centre=u-travel*.233
    dop=1.-(.073*speed)*centre/np.sqrt(centre**2+radius**2)
    start=smooth(t/lead)
    body=np.maximum(0.,np.minimum(1.,(travel*.727-u)/(travel*.41)))
    body=smooth(body)*(.39+.61*start)
    env=start*body+.63*np.exp(-abs(u)/(travel*.083))
    pos=pan*np.clip(.61*u/np.sqrt(radius**2+u*u)+.23*centre/np.sqrt(.56+centre**2),-.97,.97)
    # Recurring intercar gaps and asynchronous air paths
    phase=np.cumsum(dop,dtype='d')/SR
    link=.774/speed
    buffeting=(.5+.5*np.cos(TAU*(phase-lead)/link))**13
    growl=field(r,d,35,152)*.81+field(r,d,88,515)*.51+field(r,d,490,2900)*.21+field(r,d,1170,8800)*.14*near
    y=growl*(env*flow(r,t,.21,5.6)*(.87+.53*buffeting))[:,None]
    # Motor partials and traction inverter
    hum=np.zeros_like(t)
    for f0,v in [(65,.64),(92.38,.27),(128.4,.31),(171,.21),(258,.16),(513,.12),(1160,.06),(1320,.064),(1960,.046),(2521,.029)]:
        q=f0*TAU*phase*motor
        hum+=v*np.sin(q+np.sin(q*.013)+.61*np.sin(phase*TAU*6.6)+r.uniform(0,TAU))
    y+=((.72+.21*buffeting)*env*hum)[:,None]
    y+=np.sin(TAU*phase*42.3*motor)[:,None]*(.59*env)[:,None]
    for i in range(max(3,int(travel/link*.73))):
        for j,delay_ in enumerate([.0,.111,.508,.619]):
            at=lead+i*link+delay_/speed+r.normal()*.0055
            if at>d-.1:continue
            s=sec(.54)
            wheel=r.standard_normal(len(s),dtype='f')*np.exp(-s*37.)
            q=unit(filt(wheel,68,2960),'hit')*.57
            for f0,amp,decay in [(73,.97,.071),(168,.77,.052),(439,.41,.068),(833,.29,.101),(1943,.27,.076),(3790,.121,.047)]:
                q+=amp*np.exp(-s/decay)*np.sin(TAU*f0*s*r.uniform(.967,1.034)*dop[min(len(t)-1,count(at))])
            paste(y,pan2(fade(q,.00274,.031),r.uniform(-.35,.35),1)*((.38+.33*near)*r.uniform(.59,1.16)*env[count(at)]),count(at))
    suspension=field(r,d,68,351)*.48+field(r,d,362,1621)*.196
    y+=suspension*(env*flow(r,t,.36,12.3))[:,None]
    squeal=(.13*np.sin(phase*TAU*667*motor)+.081*np.sin(phase*TAU*686*motor)+.069*np.sin(phase*TAU*1477*motor))
    y+=(squeal*env*smooth((t-lead+.41)/.29)*flow(r,t,.71,2.3))[:,None]
    if ghost:
        y+=np.sin(TAU*phase*89.5)[:,None]*(.7*ghost*env)[:,None]
        a=band(y,713,20)+band(y,1370,31)
        y+=a*ghost*1.66
    y=filt(y,26,1340+near**2*10800)
    fade(y,.31,.62)
    x.place(b,y,g,lambda _:pos,.17,hall,void,dt-lead,mode='avg',width=.71,voice=('train',lead,travel,near))
    passby(x,b,g-1.4,.43+1.37*(1.21-near),(-.81*pan,.78*pan),weight=1.+.74*(1.-near),dt=dt,style='wide',hall=hall,void=void)
def spray(x,b,g,p=(-.23,.41),d=.61,size=1.,dt=0.,kind='spray',hall=.17,void=.054):
    r=x.r;t=sec(d);u=t/d
    if kind in ('water','wash','spray'):
        taps=stipple(r,d,377*(1.+.53/size),229/size,2190/size,.29,.055,'water')
        y=unit(filt(taps,210/size,8290),'hit')*.66
        foam=field(r,d,386/size,7980)
        deep=field(r,d,52/size,426/size)
        y+=.63*foam*flow(r,t,.51,12)[:,None]+deep*.92*flow(r,t,.58,6)[:,None]
        if kind=='water':
            y+=field(r,d,116,770)*.92*(np.exp(-u*9.))[:,None]
            y*=np.exp(-u*3.41)[:,None]
            at=.0026
        elif kind=='wash':
            y*=(smooth(u/.22)*smooth((1.-u)/.81))[:,None]
            at=.05
        else:
            y*=np.exp(-u*2.76)[:,None]
            at=.04
    elif kind=='spark':
        taps=stipple(r,d,175,3900,8280,.47,.013,'glass')
        s=r.standard_normal((len(t),2),dtype='f')
        y=unit(filt(taps,2200,13000),'hit')*.73+.43*field(r,d,1510,11900)
        y+=unit(band(s,2176/size,11),'rms')*.34+unit(band(s,5050/size,23),'rms')*.29
        y*=(np.exp(-u*4.55)*flow(r,t,.37,23))[:,None]
        at=.0023
    elif kind=='torch':
        y=field(r,d,169/size,1802/size)*.84+field(r,d,85/size,331/size)
        y+=.47*field(r,d,1204/size,7820/size)
        y*=(np.exp(-u*3.)*flow(r,t,.39,19))[:,None]
        at=.0031
    else:raise ValueError(kind)
    x.place(b,fade(y,at,d*.23),g,p,.12,hall,void,dt,mode='hit',voice=('spray',kind))
def crush(x,b,g,f0=64.,d=2.,p=.0,dt=0.,kind='stone',hall=.34,void=.16):
    t=sec(d);r=x.r
    c,volume,rate=(1.,1.,1.) if kind=='stone' else (2.2,.4,.66) if kind=='iron' else (.43,1.13,.71)
    y=field(r,d,38,160)*flow(r,t,.41,3.4)[:,None]*np.exp(-t[:,None]*3.42/d)
    taps=stipple(r,d,79*c,102,1880*c,.61,.052,'grain')
    y+=.37*unit(filt(taps,212,5710),'rms')*np.exp(-t[:,None]*4.18/d)
    y+=.67*field(r,d,92,391*c)*np.exp(-t[:,None]*4.51/d)
    y+=.41*field(r,d,324,2410*c)*np.exp(-t[:,None]*9.18/d)
    y+=.43*field(r,d,1001,4430*c)*np.exp(-t[:,None]*34.87/d)
    y+=membrane(r,f0,d,.76)[:,None]*.69
    y=fade(np.tanh(y*.79)*1.26,.0027,d*.161)
    x.place(b,y,g,p,.22,hall,void,dt,mode='hit',voice=('crush',kind))
def sparks(x,b,g,p=.28,d=.48,s=1.,dt=0.):
    spray(x,b,g,(-.16,.66),d,s,dt,'spark')
    t=sec(d*1.79)
    f=x.r.uniform(1020,1760)/s
    w=(.84+.21*changed(t,x.r,24))*np.exp(-t*8.33/d)
    tone=(np.sin(f*TAU*t)+np.sin(f*TAU*t*1.235)*.61+np.sin(f*TAU*t*1.984)*.33)*w
    x.place(b,fade(tone,.00064,.071),g-5.92,p,.27,.32,.087,dt+.005,mode='hit',voice=('sparks',))
def wing(x,b,g,pan=.0,dt=0.,size=1.,hall=.19,void=.06):
    # Two creases and the air displaced at full stretch.
    rustle(x,b,g-.54,.179*size,pan,dt-.051*size,'fold',size,hall,void)
    rustle(x,b,g-3.2,.137*size,pan,dt+.069*size,'fold',size*.9,hall,void)
    passby(x,b,g,.227*size,pan,weight=1.2*size,dt=dt,style='cloth',hall=hall,void=void)
def sheen(x,b,g,d=1.52,pan=(-.63,.66),size=1.,dt=0.,hall=.46,void=.31):
    r=x.r
    # A shower of drifting overtones. A set of parallel trajectories with related transpositions.
    a=np.zeros((count(d),2),'f')
    for i in range(max(4,round(29*d))):
        f=r.choice([878,1174,1321,1567,1762,2349,2640,3520])*r.choice([1,2])*r.uniform(.989,1.012)/size
        t=sec(r.uniform(.124,.438))
        env=np.exp(-t*r.uniform(8.,21.))
        tone=np.sin(TAU*f*t.astype('d'))*env
        p=r.uniform(-.966,.966)
        paste(a,pan2(fade(tone,.0061,.061),p,1.)*r.uniform(.048,1.),int(r.random()**1.51*len(a)))
    y=filt(a,1013/size,11333)
    x.place(b,fade(y,.019,d*.44),g,pan,.03,hall,void,dt,mode='hit',width=1.071,voice=('sheen',))
def rift(x,b,g,d=2.3,size=1.,dt=0.,pan=(-.37,.17),up=True):
    # Pressure rises precede an impact. The fundamental of the glide passes to the next octave.
    t=sec(d);u=t/d;v=u if up else 1.-u
    motion=smooth((v-.07)/.93)
    r=x.r
    s=x.r.uniform(44.,56.)/size
    base=s*np.exp2(motion*1.62)
    phase=np.cumsum(base,dtype='d')*TAU/SR
    y=np.zeros((len(t),2),'f')
    for i,(f,a) in enumerate(((.5,.43),(1.,.63),(1.018,.21),(2.,.36),(3.,.212),(4.051,.126),(8.,.113),(11.,.061),(16.,.048))):
        h=np.sin(phase*f)*flow(r,t,.27,4.6)*motion**(.61+.09*i)
        y+=pan2(h*a,(-1)**i*.077*i,1.)
    y+=field(r,d,36,183)*.82+field(r,d,144,1300)*.48*motion[:,None]+field(r,d,1270,6440)*.26*motion[:,None]**1.73
    y*=(motion**.96*flow(r,t,.16,4))[:,None]
    x.place(b,fade(y,.018,.038),g,pan,.13,.26,.12,dt-d if up else dt,mode='hit',voice=('rift',up))
