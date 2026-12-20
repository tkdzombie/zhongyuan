"""Bowed, struck and plucked objects coupled to wood, air, metal and porcelain."""
from player import *
from modes import bank

def scalar_body(f0,formants):
    return sum(gain/(1+((f0-f)/df)**2) for f,df,gain in formants)
# Body admittance peaks and widths are compositional parameters, not replicas of a particular maker's instrument.
BODY={
 'qin':[(102,26,.58),(186,45,1),(298,74,.8),(552,121,.66),(840,178,.37),(1310,100,.18),(1860,295,.21),(2580,220,.09),(3680,560,.055)],
 'zheng':[(173,50,.76),(318,134,1.),(595,115,.75),(810,142,.63),(1165,320,.41),(1780,241,.54),(2920,540,.28),(4180,713,.18),(7000,2440,.05)],
 'pi':[(238,66,.67),(425,82,.89),(694,132,1.2),(1090,90,.86),(1780,235,.97),(2230,180,.82),(3350,330,.5),(4370,300,.29),(5840,580,.22),(7920,1620,.17)]
}
def pluck(rng,key,dur,typ='zheng',strike=.62,bend=0.,pinch=None,harm=1,touch=0):
    p=midi(key);f=hz(p);t=sec(dur)
    light=typ=='zheng';qin=typ=='qin';pi=typ=='pi'
    base=.153 if light else .231 if qin else .103
    point=(base if pinch is None else pinch)*rng.uniform(.87,1.12)
    bridge=.073 if light else .111 if qin else .085
    stiffness=(.000039 if light else .000074 if pi else .000016)*rng.uniform(.86,1.19)*(1.+f/2400)
    # Tension initially goes up in both transverse planes.
    cents=(8+17*strike)*np.exp(-t/.057)+(2.6+6*strike)*np.exp(-t/.21)
    if bend:
        if isinstance(bend,(list,tuple)):cents+=curve(t,bend)
        else:
            w=smooth((t-.205)/.133)
            cents+=bend*w+13*w*np.sin(t*TAU*rng.uniform(4.4,5.3))
    if touch:
        cents+=touch*np.sin(t*TAU*rng.uniform(4.4,5.3))*smooth((t-.24)/.39)
    phase=np.cumsum(f/SR*np.exp2(cents/1200.),dtype='d')
    spec=[]
    for h in range(1,min(82,1+int(16300/f))):
        k=h*np.sqrt((1+stiffness*h*h)/(1+stiffness))
        if k*f>17100:continue
        exc=np.sin(PI*h*point)
        if harm>1 and h%harm!=0:exc*=.032
        read=np.sin(PI*h*bridge)
        # Finger position, transmission through the bridge, soundboard modes.
        gain=exc*read/(h**(1.02 if qin else .95))*(.045+scalar_body(f*k,BODY[typ]))**.85
        gain*=1/(1+(h*f/(2130+strike*8490))**2)
        gain*=rng.uniform(.83,1.19)
        if h==1:gain*=1.15
        tau=(1.23 if light else 1.03 if qin else .55)*rng.uniform(.88,1.15)
        tau/=1.+(f/720)**.91+(h/6.5)**1.65+(k*f/3900)**2
        # Small coupling to the perpendicular polarization gives two crossing decay slopes.
        offset=.25+rng.uniform(-.038,.038)
        spec.append([k,offset,gain,gain,np.exp(-1/(SR*tau)),1.])
        spec.append([k*rng.uniform(.9982,1.0019),offset+rng.uniform(-.08,.08),gain,gain,np.exp(-1/(SR*tau*1.61)),.28])
    tone=bank(phase,spec)
    tone=unit(tone,'hit')
    # The edge of the nail arrives a few milliseconds ahead of the vibrating string.
    grain=rng.standard_normal(len(t),dtype='f')
    noise=grain*np.exp(-t/(.010 if pi else .0068))*smooth(t/.001)
    scratch=unit(filt(noise,1580 if not qin else 830,12600 if pi else 8000),'hit')
    box=np.zeros_like(t)
    for fc,w,a in BODY[typ]:
        if fc>4000:continue
        box+=a*unit(band(noise,fc,19+fc/300),'hit')
    attack=unit(box,'hit')*.17+scratch*(.045+strike*.068)
    tone=delay(tone,.0026,.082,2)
    tone*=smooth(t/.0028)
    if bend:
        travel=np.gradient(cents)*SR
        rub=unit(filt(grain,345,3300))
        tone+=.019*rub*sat(abs(travel)/1600)*np.exp(-t/.73)
    y=filt(tone+attack,42,15500 if not qin else 9200)
    return fade(y,.0006,min(.225,dur*.24))
def bronze(rng,key,d,kind='bell',bright=.6):
    f=hz(key)
    # Bell, mouth of a singing bowl, a porcelain cup, a pair of tuned stone chimes, handbell.
    ids={'bell':[(.499,1.1,.79),(1,1.,1.),(1.193,.6,.62),(1.49,.74,.55),(2.01,.90,.81),(2.667,.48,.46),(3.131,.36,.37),(4.491,.28,.29),(5.419,.21,.21),(6.79,.15,.18),(8.21,.11,.12),(11.22,.091,.07)],
         'bowl':[(.5,.03,.28),(1,1.,1.),(2.693,.35,.7),(5.14,.21,.28),(8.7,.09,.17),(12.85,.061,.12)],
         'cup':[(.991,.3,.46),(1.,1,1.),(2.37,.52,.41),(3.109,.31,.35),(4.12,.27,.26),(5.71,.21,.18),(7.3,.166,.19)],
         'stone':[(1.,1.,1.),(1.523,.23,.51),(2.008,.71,.57),(3.009,.37,.3),(4.67,.17,.16),(7.309,.11,.1),(10.47,.08,.11)],
         'wind':[(1,1.,1.),(2.07,.165,.94),(2.92,.545,.71),(4.57,.39,.56),(6.236,.23,.36),(8.29,.26,.25),(11.23,.28,.24)]}
    decay={'bell':3.82,'bowl':2.11,'cup':.31,'stone':.75,'wind':.85}[kind]
    t=sec(d);phase=t.astype('d')*f+.04*(1.-np.exp(-t*120.))
    rows=[]
    for ratio,amp,rt in ids[kind]:
        if ratio*f>17000:continue
        a=amp*(1+max(ratio-1,0)*.3)**(2*bright-1.1)
        q=np.exp(-1./(rt*SR*decay))
        rows.append([ratio,rng.random(),a,a,q,1])
        rows.append([ratio+rng.uniform(.21,.91)*np.sqrt(ratio)/f,rng.random(),a,a,q,.47])
    sound=unit(bank(phase,rows),'hit')
    sound*=smooth(t/(.011 if kind=='bell' else .003))
    scrape=rng.standard_normal(len(t),dtype='f')*np.exp(-t*(75 if kind=='bell' else 237))
    sound+=unit(filt(scrape,67,1950+5900*bright),'hit')*(.024+.128*bright)
    return fade(sound,.0007,min(.41,.21*d))
from vowels import group
class Silk(Players):
    def note(self,b,ins,key,dur,g,**kw):
        if ins in pitches:
            return super().note(b,ins,key,dur,g,**kw)
        if not key or key=='-' or g<=-120:return
        p=midi(key);d=dur*self.b
        pan=kw.pop('pan',0.)
        dt=kw.pop('dt',0.)+self.r.normal()*kw.pop('swing',.004)
        room=kw.pop('room',.12);hall=kw.pop('hall',.36);void=kw.pop('void',.065)
        width=kw.pop('width',.86);early=kw.pop('early',None)
        v=kw.pop('v',.61)
        expr=kw.pop('expr',1.)
        far=kw.pop('far',0.)
        hp=kw.pop('hp',None);lp=kw.pop('lp',None)
        mode='hit'
        if ins in BODY:
            x=pluck(self.r,p,d,ins,v,**kw)
        elif ins in ['bell','bowl','wind','cup','stone']:
            x=bronze(self.r,p,d,ins,v)
        elif ins=='ch':
            x=group(self.r,p,d,force=v,**kw)
            dt-=.108;mode='avg'
        else:raise ValueError(ins)
        self.place(b,filt(x,hp,lp),g,pan,room,hall,void,dt,width,mode,expr,early,far,voice=('note',ins))
    def choir(self,b,keys,dur,g,syll='oa',v=.7,n=7,expr=(.56,1.,.87),hall=.57,void=.25,**kw):
        if isinstance(keys,str):keys=keys.split()
        for j,k in enumerate(keys):
            p=midi(k)
            self.note(b,'ch',p,dur,g-.079*(p-58),pan=.22*np.sin(j*2.09),syll=syll,v=v,count_people=n,expr=expr,hall=hall,void=void,**kw)
