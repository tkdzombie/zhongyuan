"""Percussion ensemble, winds and large performing groups. Beat unit follows picture."""
from silk import *
def membrane(rng,f=52,dur=1.6,hit=.92):
    t=sec(dur)
    w=rng.uniform(.036,.068)
    # Drop in head tension after a mallet strike. Several families of circular modes.
    u=f*t.astype('d')+f*hit*(w*.32*(1.-np.exp(-t/w))+.025*(1.-np.exp(-t/.006)))
    spec=[]
    for r,v,q in [(1.,1.,.38),(1.589,.49,.17),(2.14,.32,.18),(2.297,.26,.34),(2.658,.201,.13),(2.919,.116,.10),(3.606,.106,.09),(4.506,.093,.054),(5.13,.099,.028),(7.175,.084,.025),(10.13,.042,.033),(13.16,.035,.026)]:
        decay=q*rng.uniform(.86,1.15)*(1.06-.12*hit)*(72/f)**.49
        spec.append([r,rng.random() if r>1.1 else .021,v,v,np.exp(-1./(SR*decay)),1.])
    r=bank(u,spec)
    noise=rng.standard_normal(len(t),dtype='f')
    beater=filt(noise,125,1580+3310*hit)*np.exp(-t/.021)
    r+=unit(beater,'hit')*(.16+.18*hit)
    r=np.tanh(r*1.06)
    return fade(r,.0013,.12)

def wave_floor(key,d,level=.5,drift=0):
    t=sec(d);f=hz(key)
    phase=TAU*f*t.astype('d')
    if drift:phase+=drift*(1.-np.exp(-t*4))*f*.25
    y=np.sin(phase)+level*(.33*np.sin(2.*phase+.13)+.173*np.sin(3.*phase+.2)+.076*np.sin(4.*phase+.5))
    return np.tanh(y*(.76+.18*level)).astype('f')
def airy(x,rng,f,amt=.1):
    n=len(x);t=np.arange(n,dtype='f')/SR
    source=rng.standard_normal(n,dtype='f')
    a=unit(filt(source,900,6150))
    vowel=band(source,2*f,9)+band(source,3*f,6)*.57+band(source,4*f,8)*.42
    wind=unit(vowel,'avg')*.6+.4*a
    return wind*(.7+np.exp(-t/.12)*1.34+changed(t,rng,6)*.086)*amt
class Pit(Silk):
    def sub(self,b,key,dur,g,shape=(.70,1.,.86),atk=.115,rel=.42,level=.8,dt=0.,drift=0.):
        t=dur*self.b
        x=wave_floor(key,t+rel,level,drift)
        fade(x,atk,rel)
        self.place(b,x,g,0.,0.,0.,0.,dt=dt,mode='hit',shape=shape,voice=('sub',))
    def breath(self,b,key,dur,g,v=.6,pan=-.14,dt=0.,expr=(.77,1.,.91,.63),slide=0.,vib=12.,leg=False,void=.23,hall=.46,fall=0.,tone='fl',swing=.006,art=.08,air=-20):
        p=midi(key);f=hz(p);d=dur*self.b
        self.note(b,tone,p,dur,g,pan=pan,dt=dt,v=v,leg=leg,atk=min(.08,d*.26),rel=min(d*.39,.16),swing=swing,slide=slide,vib=vib,fall=fall,expr=expr,void=void,hall=hall,lp=11500)
        t=sec(d+.14)
        pitch=bendshape(self.r,d,'fl',slide,vib,fall)(t)
        phase=np.cumsum(f/SR*np.exp2((pitch+1.62)/1200.),dtype='d')
        # Air column + a little reed edge. Independent breath and harmonic content.
        rows=[[1,.18,.94,.64,1.,1.],[2,.14,.14,.295,1.,1.],[3,.26,.18,.28,1.,1.],[4,.27,.053,.081,1.,1.],[5,.06,.065,.035,1.,1.],[7,.16,.038,.042,1.,1.],[9,.083,.034,.029,1.,1.]]
        voice=bank(phase,rows,smooth((t-.04)*6))
        buzz=voice+.195*np.tanh(4*voice)
        a=airy(buzz,self.r,f)
        fade(a,.029,.142)
        fade(buzz,min(.085,d*.31),.136)
        self.place(b,a,g+air,pan,.1,hall,void,dt-.063,shape=expr,voice=('breath',))
        self.place(b,buzz,g-12.8,pan,.1,hall,void,dt+.008,shape=expr,voice=('breath',))
    def bamboo(self,b,notes,g,trans=0,**kw):
        for key,d,*q in notes:
            if key not in (None,'-'):
                opts={**kw,**(q[1] if len(q)>1 else {})}
                self.breath(b,midi(key)+trans,opts.pop('dur',.955*d),g+(q[0] if q else 0.),**opts)
            b+=d
        return b
    def drum(self,b,g,typ='earth',pan=0.,dt=0.,tun=1.,hall=.28,void=.04):
        # A different timing, strike position and room path for each head.
        r=self.r
        def alt(m):return r.integers(1,m+1)
        def drift(a):return np.exp2(r.uniform(-a,a)/1200)
        v='ff' if g>-16.5 else 'f' if g>-19.8 else 'mf' if g>-24 else 'mp' if g>-30. else 'pp'
        w1=dt+r.normal()*.0042
        if typ in ('earth','war','floor','heart','giant'):
            islow=typ in ('earth','floor','giant','heart')
            c=6 if g>-17 else 4 if g>-24 else 3
            size=(.77 if islow else 1.06)*tun
            self.perc(b,f'BDrumNewhit_v{c}_rr{alt(2)}_Sum',g-2.8,pan*.58,size*drift(32),dur=2.8,dt=w1,hall=hall,void=void,hp=27)
            if typ!='war':
                hz0={'floor':47,'heart':54,'earth':60,'giant':44}[typ]*tun*drift(21)
                x=membrane(r,hz0,2.05,.86 if typ!='heart' else .43)
                self.place(b,x,g-2.6,pan*.5,.17,hall*.46,void,dt-.002,mode='hit',voice=('drum',typ))
            if typ=='heart':return
            if typ in ['giant','earth','war']:
                k='EthnicLargeMallet_hit_'+(f'ff_{alt(2)}' if v=='ff' else 'f_1' if v=='f' else 'mf_1')
                self.perc(b,k,g-3.6,pan-.15,.83*tun*drift(49),dt=dt+.004,hall=hall,void=void)
                self.perc(b,'EthnicLargeSticks_hit_'+('fff_1' if v=='ff' else 'f_'+str(alt(2)) if v=='f' else 'mf_'+str(alt(2))),g-5.9,pan+.18,.96*tun*drift(64),dt=dt-.008,hall=hall,void=void)
            if typ=='giant':
                self.perc(b,f'tenor_fff_{alt(4)}',g-6.8,pan+.38,.73*tun*drift(44),dt=dt+.017,hall=hall+.13,void=void)
                self.perc(b,f'EthnicLargeStick_rimshot_{alt(3)}',g-12.3,pan-.48,.51*tun,dt=dt+.025,hall=.43,lp=6800)
                self.note(b,'cb.','D2',.48,g-8.9,pan=.22,dt=dt+.006,lp=2700)
        elif typ in ('skin','rim','hand','throat','slap'):
            if typ=='rim':
                self.perc(b,f'EthnicLargeStick_rimshot_{alt(3)}',g,pan,tun*drift(36),dt=w1,hall=hall,void=void,lp=9600)
            elif typ=='hand':
                n={'ff':2,'f':2,'mp':4,'pp':4}[v if v!='mf' else 'mp']
                self.perc(b,f'EthnicLargeHand_hit_{v if v!="mf" else "mp"}_{alt(n)}',g,pan,tun*drift(52),dt=w1,hall=hall,void=void)
            elif typ=='slap':
                k='fff_1' if v=='ff' else 'f_'+str(alt(2)) if v=='f' else 'mf_'+str(alt(2)) if v=='mf' else v+'_1'
                self.perc(b,'EthnicLargeSticks_hit_'+k,g,pan,tun*drift(49),dt=w1,hall=hall,void=void)
            else:
                s=(.56 if typ=='throat' else .94)*tun
                n={'ff':3,'f':2,'mf':4,'mp':1,'pp':4}[v]
                self.perc(b,f'tenor_{v}_{alt(n)}',g,pan,s*drift(48),dt=w1,hall=hall,void=void)
        elif typ in ('hi','lo','block','clack'):
            c=3 if g>-21 else 2 if g>-28 else 1
            if typ in ('hi','lo'):k=f'LogDrum{typ.capitalize()}_MedM_v{c}_rr{alt(2)}_Sum'
            elif typ=='block':k=f'slitdrum2_ff_{alt(3)}'
            else:k=f'Claves1_Hit_v{c}_rr{alt(2)}_Sum'
            self.perc(b,k,g,pan,tun*drift(25),dt=w1,hall=hall,void=void,lp=11600,attack=.00005)
        else:raise KeyError(typ)
    def drums(self,b,seq,g,typ='earth',pan=0.,**opt):
        for item in seq:
            if isinstance(item,(float,int)):item=(item,)
            off,*a=item
            self.drum(b+off,g+(a[0] if a else 0),a[1] if len(a)>1 else typ,a[2] if len(a)>2 else pan,**opt)
    def rattle(self,b,dur,g1,g2,step=.25,typ='skin',pan=.36,tun=1.,jitter=.014):
        n=round(dur/step)
        for i in range(n):
            w=i/max(1,n-1)
            self.drum(b+step*i,g1+w*(g2-g1)+self.r.uniform(-.75,.75)-(i%2),typ,pan*((i%2)*2-1)*self.r.uniform(.62,1.11),dt=self.r.normal()*jitter,tun=tun*(.945+.095*(i%2)))
    def gong(self,b,g,k='mf',speed=.73,pan=-.14,d=10.,dt=0.,hall=.45,void=.23,rev=False,lp=12700):
        self.perc(b,'gong_hit_'+k,g,pan,speed,dur=d,dt=dt,hall=hall,void=void,reverse=rev,hp=40,lp=lp)
    def crash(self,b,g,typ='ff_loose',speed=.86,pan=.21,d=5.,dt=0.,hall=.41,void=.14):
        self.perc(b,'crash_hit_'+typ,g,pan,speed,dur=d,dt=dt,hall=hall,void=void,hp=172,lp=15000)
    def swell(self,end,dur,g,kind='cym',pan=-.24,rate=1.,void=.16,release=2.5):
        seconds=dur*self.b
        if kind=='cym':
            name='susCymb1-cresc-'+('Short' if seconds<1.96 else 'Median' if seconds<5.35 else 'Long')+'_v1'
        elif kind=='gong':
            name='gong_roll_'+('medium' if seconds<5.35 else 'long')+'_ff'
        elif kind=='scrape':
            name='susCymb1-scrape1_v1'
        else:raise ValueError(kind)
        t=percs[name];off=max(0.,t.first-.027)
        speed=(t.peak-off)/seconds*rate
        self.perc(end,name,g,pan,speed,dur=seconds/rate+release,dt=-seconds/rate,attack=min(seconds*.28,.5),snap=False,hall=.4,void=void,shape=[.32,1.,1.,.84],lp=14800)
    def timp(self,b,key,g,dt=0.,dur=3.6,roll=False,shape=1.,pan=.12):
        f=hz(key)
        fs=[91,124,137,166,199] if roll else [91,123,141,167,189]
        i=int(np.argmin(abs(np.log2(np.array(fs)/f))))
        speed=f/fs[i];k=3 if roll or i==0 else (4 if g>-20 else 3)
        name=f'Timpani{i+1}_'+('Roll' if roll else 'Hit')+f'_v{k}_rr{1 if roll else self.r.integers(1,3)}_Sum'
        self.perc(b,name,g,pan,speed,dur=dur,dt=dt,shape=shape,hall=.28,void=.045,attack=.119 if roll else .001)
    def strings(self,b,keys,dur,g,expr=(.55,.92,1.,.85),v=.62,atk=None,rel=.31,trem=False,leg=False,hall=.35,void=.052,dt=0.,seats=None):
        if isinstance(keys,str):keys=keys.split()
        for j,note in enumerate(keys):
            if isinstance(note,tuple):k,d=note
            else:k,d=note,0.
            p=midi(k)
            if seats is not None:ins=seats[j]
            else:ins='cb' if p<36 else ('vc' if p<49 or (p<=55 and j==0) else 'va' if p<=64 else 'vn')
            if trem:ins+='~'
            base=PANS[ins[:2]]+(-.084 if j%2 else .084)
            self.note(b,ins,p,dur,g+d+np.clip((58-p)*.081,-3.,2.),pan=base,v=v,expr=expr,atk=atk,rel=rel,leg=leg,hall=hall,void=void,dt=dt)
    def brass(self,b,keys,dur,g,v=.87,expr=(.75,1.,.94,.8),dt=0.,accent=False,hall=.42,rel=None,seats=None):
        if isinstance(keys,str):keys=keys.split()
        for j,note in enumerate(keys):
            if isinstance(note,tuple):k,d=note
            else:k,d=note,0.
            p=midi(k)
            ins=seats[j] if seats is not None else 'tu' if p<40 else ('tb' if p<51 else 'hn' if p<66 else 'tp')
            self.note(b,ins,p,dur,g+d+np.clip((54-p)*.112,-4.,2.),v=v,expr=expr,hall=hall,dt=dt,rel=rel)
            if accent:self.note(b,ins+'.',p,min(.56,dur),g+d-4.4,v=v,dt=dt,hall=hall)
    def horns(self,b,notes,g,v=.80,trans=0,crown=0.,**opt):
        self.line(b,'hn',notes,g,v=v,trans=trans,length=.998,hall=.43,pan=-.32,**opt)
        self.line(b,'hn',notes,g-2.5,v=min(1.,v+.18),trans=trans,length=.982,hall=.415,pan=.205,detune=6.,dt=.021,**opt)
        if crown:self.line(b,'tp',notes,g+crown,v=v,trans=trans+12,length=.928,hall=.44,pan=.27,dt=.018,**opt)
    def bow(self,b,ins,pattern,g,pan=None,trans=0,**kw):
        for t,p,d,*tail in pattern:
            adj=tail[0] if tail else 0
            opt={'pan':pan,**kw,**(tail[1] if len(tail)>1 else {})}
            self.note(b+t,ins,midi(p)+trans,d,g+adj,**opt)
