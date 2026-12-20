"""Open-air reed, clappers, small rising and falling luo. A different colour for the procession."""
from stage import *
def reed(x,b,notes,g,trans=0,pan=-.21,push=.69,hall=.49,void=.17):
    for key,d,*args in notes:
        if key is None:
            b+=d;continue
        p=midi(key)+trans;f=hz(p)
        gain=g+(args[0] if args else 0)
        bend=args[1] if len(args)>1 else 0.
        tail=args[2] if len(args)>2 else 0.
        length=d*x.b
        dt=x.r.normal()*.005
        t=sec(length+.063)
        flux=changed(t,x.r,13.7)
        vib=x.r.uniform(16,31)
        wob=bendshape(x.r,length,'ob',bend,vib,tail)(t)
        flutter=1.+.064*np.sin(TAU*x.r.uniform(5.21,6.71)*t)*smooth((t-.14)/.14)
        cents=wob+flux*2.61+4*np.sin(t*TAU*22.3)*np.exp(-t*7.)
        phase=np.cumsum(f/SR*np.exp2(cents/1200.),dtype='d')
        spec=[]
        # A thin double reed with a flaring bore. Break up the harmonic comb above 4k.
        for j in range(1,min(42,int(13500/f))):
            body=scalar_body(f*j,[(460,221,1.),(1100,436,1.12),(1720,310,1.27),(2340,446,1.16),(3160,405,1.02),(4510,711,.56),(5770,918,.31)])
            a=body/j**.57*x.r.uniform(.91,1.08)
            if j%2==0:a*=.86
            if j==1:a*=1.31
            spec.append([j,.17*x.r.random()+.051*j,a*.78,a*(1.+push*.11*j/(1.+.13*j)),1.,1.])
        y=bank(phase,spec,smooth(t/.09))
        y=unit(y,'avg')
        air=unit(filt(x.r.standard_normal(len(t),dtype='f'),1201,8050))
        y=np.tanh(.82*y)*flutter*(1.+.049*flux)+.038*air*(.5+np.exp(-t*21.)*1.27)
        y=filt(y,183,7390)
        fade(y,min(length*.31,.039),.073)
        x.place(b,y,gain-2.61,pan,.16,hall,void,dt-.017,shape=[.94,1.,.91],voice=('reed',))
        x.note(b,'ob',p,d*.934,gain-3.76,pan=pan+.063,v=.83,slide=bend,fall=tail,atk=.021,rel=.061,vib=vib*.78,hall=hall,void=void,dt=dt+.007,leg=length<.34,lp=7390)
        x.note(b,'tp',p,d*.93,gain-9.43,pan=pan-.08,v=.63,slide=bend,fall=tail,atk=.016,rel=.081,vib=vib*.96,hall=hall,void=void,dt=dt+.013,lp=6760)
        b+=d
    return b
def luo(x,b,g,small=True,p=.29,speed=1.,dt=0.,muted=False,hall=.47,void=.13):
    # Opposite bend directions on the two boss gongs.
    rng=x.r
    d=(.88 if small else 2.11)/speed
    if muted:d*=.33
    t=sec(d)
    f=speed*(734. if small else 347.)*rng.uniform(.986,1.014)
    z=np.exp(-t*(10.1 if small else 6.91))
    pitch=f*(1.+(-.19 if small else .16)*z+.0073*np.sin(TAU*4.23*t))
    ph=np.cumsum(pitch,dtype='d')/SR
    rows=[]
    for ratio,gain,T in [(1.,1.,.34),(1.032,.31,.23),(1.73,.17,.13),(2.069,.41,.28),(2.131,.212,.19),(2.841,.24,.151),(3.546,.34,.113),(4.073,.24,.11),(5.138,.18,.071),(6.935,.147,.12),(8.69,.146,.083)]:
        rows.append([ratio,rng.uniform(0.,1.),gain,gain,np.exp(-1./(T*d*SR)),1.])
    body=bank(ph,rows)
    edge=unit(filt(rng.standard_normal(len(t),dtype='f'),1910,9190))
    y=body+.38*edge*np.exp(-t*29.)
    x.place(b,fade(y,.00073,d*.24),g-2.83,p,.24,hall,void,dt,mode='hit',voice=('luo',))
    x.perc(b,'gong_smack_'+str(rng.integers(1,4)),g-3.6,p,speed*(1.26 if small else .84),dur=d,dt=dt,hall=hall,void=void,lp=10300)
def ban(x,b,g,p=-.31,speed=.83,dt=0.):
    x.drum(b,g,'block',pan=p,tun=speed,dt=dt,hall=.37)
    x.drum(b,g-2.83,'clack',pan=p-.091,tun=speed*.87,dt=dt+.012,hall=.339)
    x.drum(b,g-5.83,'rim',pan=p+.124,tun=speed*1.17,dt=dt+.004,hall=.29)
