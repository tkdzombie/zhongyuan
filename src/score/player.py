"""Take selection, articulation, expression and phrasing. All notation pitches use C4=60."""
from atelier import *
from collections import defaultdict,Counter,OrderedDict

Take=namedtuple("Take","ins note vel cents confidence amp first on peak end dur rate path")
if not META.exists():
    import prepare
    prepare.run()
dbase=[Take(*v) for v in json.loads(META.read_text())]
pitches=defaultdict(list)
percs={}
for recording in dbase:
    if recording.ins=='perc':
        k=Path(recording.path).stem
        if k in percs:k=Path(recording.path).parent.name+'_'+k
        percs[k]=recording
    else:pitches[recording.ins].append(recording)
mf={k:max(t.vel for t in takes) for k,takes in pitches.items()}
@lru_cache(250)
def load(p,n=None,off=0):
    a,sr=sf.read(ROOT/p,dtype='f',always_2d=True,frames=n if n else -1,start=off)
    return a

def samples(t,u,length,speed):
    frames=max(1,int(np.ceil(min(length*speed+.02,t.dur-u)*t.rate/4096)))*4096
    a=load(t.path,frames,round(t.rate*u))
    a=pitch(a,speed,t.rate)[:count(length)]
    return filt(a,24)
def sustain(a,n,p,end):
    # Make long bow strokes without looping the attack. Crossfades span a whole number of cycles.
    length=min(len(a),int(end*SR))
    if n<=length or length<.43*SR:return a
    period=SR/hz(p)
    k=int(round(round(.531*length/period)*period))
    join=int(round(round(.24*length/period)*period))
    endat=length-join-count(.08);src=endat-k
    if src<100:return a
    b=np.zeros((n,2),'f')
    b[:length]=a[:length]
    for j in range(endat,n,k):
        q=min(n-j,k)
        z=min(q,join)
        w=smooth(np.linspace(0,1,join,dtype='f')[:z])[:,None]
        b[j:j+z]=a[endat:endat+z]*(1.-w)+a[src:src+z]*w
        b[j+z:j+q]=a[src+z:src+q]
    return b

PANS={'hn':-.31,'tp':.19,'tb':.32,'tu':.07,'vn':-.44,'va':.13,'vc':.37,'cb':.15,'fl':-.17,'ob':.09,'bs':.18,'gl':.42,'hp':-.51,'hu':.06,'pf':-.05}
def select(inst,p,v,cnt):
    def metric(t):
        extra=abs(t.cents)*.021 if abs(t.cents)>22 and t.confidence>3 else 0.
        # Reject takes with a long, very quiet or unstable speech.
        if (t.on-t.first>.88 and inst in ('huv','vc~')) or (inst=='vc~' and t.amp<.007):extra+=3.
        velocity=abs((t.vel-1)/max(1,mf[inst]-1)-v)
        return abs(p-t.note)+velocity*3.3+extra
    a=pitches[inst];k=sorted(a,key=metric)
    equiv=[t for t in k if t.note==k[0].note and t.vel==k[0].vel and abs(metric(t)-metric(k[0]))<.18]
    return equiv[cnt%len(equiv)]
def safe_cents(t):
    if t.ins.startswith('hu') or t.ins=='gl':return t.cents
    if t.confidence<1.6:return np.clip(t.cents,-7.,7.)*.6
    if t.ins in ('pf','hp'):return np.clip(t.cents,-15,15)
    return np.clip(t.cents,-21,21)*.82
def bendshape(rng,d,ins,slide,vib,fall):
    phase=rng.random()*TAU
    fr=rng.uniform(4.6,5.62);q=rng.uniform(.72,1.05)
    def apply(t):
        c=np.zeros_like(t)
        if slide:
            if isinstance(slide,(tuple,list)) and isinstance(slide[0],(tuple,list)):c+=curve(t,slide)
            else:
                f,length=slide if isinstance(slide,(tuple,list)) else (slide,min(.16,.31*d))
                c+=f*(1.-smooth(t/length))
        if vib:
            c+=vib*np.sin(TAU*(t*fr+.07*np.cos(10*t)+.04*t*t)+phase)*smooth((t-min(d*.25,.26))/(min(.45,d*.35)))*q
        if fall:c+=fall*smooth((t-d+.165)/.26)
        return c
    return apply
class Players(Stage):
    def __init__(self,index,**kw):
        super().__init__(index,**kw)
        self.hits=Counter()
    def note(self,b,ins,key,dur,g,pan=None,v=.53,detune=None,leg=False,atk=None,rel=None,expr=1.,swing=None,dt=0.,room=None,hall=None,void=None,width=None,slide=0.,vib=None,fall=0.,lp=None,hp=None,far=0.,early=None,phase=None):
        if key is None or key=='-' or g<=-120:return
        p=midi(key)
        d=dur*self.b
        if d<.015:return
        c=ins[:2]
        short=ins.endswith('.') or ins in ('vnp','vcp','hp','gl','pf')
        wind=c in ('ob','fl','bs')
        solo=c=='hu'
        strings=c in ('vn','va','vc','cb')
        brass=c in ('tu','hn','tb','tp')
        hit=ins in ('gl','pf','hp')
        if pan is None:pan=PANS[c]+self.r.uniform(-.025,.025)
        if detune is None:detune=self.r.normal()* (1.25 if solo or wind or hit else 2.7)
        if swing is None:swing=.005 if short else .009
        if vib is None:vib=(self.r.uniform(12,24) if solo and not short else (6. if wind and ins in ('fl','ob') else 0.))
        if room is None:room=.12 if hit or solo else .21
        if hall is None:hall=.32 if not brass else .375
        if void is None:void=.03
        if width is None:width=.67 if brass or strings else .8 if c=='pf' else .39
        if atk is None:atk=(.001 if hit or short else min(.32*d,.110 if leg or strings else .038))
        if rel is None:rel=(.43 if hit else .114 if short else min(.36,max(.052,.21*d)) if not leg else min(.116,d*.3))
        j=self.hits[ins,p]
        self.hits[ins,p]+=1
        t=select(ins,p,v,j if phase is None else phase)
        speed=2**((p-t.note+(detune-safe_cents(t))/100)/12)
        if not short and leg:
            off=max(.19,t.first+.13,min(t.on+.045,t.dur*.25))+self.r.uniform(0,.09)
            before=min(atk*.59,.088)
        else:
            if short:
                off=max(0.,t.first-.017)
                before=min(((t.first+t.on)*.5-off)/speed,.078)
            else:
                off=max(0.,t.first-.022,t.on-(.18 if not strings or d<.4 else .37))
                before=min((t.on-off)*.73/speed,.204,d*.27)
        dur=max(.028,d+before+rel)
        n=count(dur)
        total=dur+(.12 if slide or fall or vib else 0.)
        a=samples(t,off,total,speed)
        if len(a)<50:raise RuntimeError(t)
        if not short and (t.end-off)/speed<dur+.18:
            a=sustain(a,count(total),p,(t.end-off)/speed-.10)
        if slide or fall or vib:
            a=warp(a,bendshape(self.r,d+before,ins,slide,vib,fall))
        a=a[:n]
        # Solo takes have a real inhalation and a variety of bow and breath envelopes.
        # Local gain follows only a portion of their dynamic range.
        if lp is None:lp=17400 if hit else 5800+v*10500 if not solo else 7600+v*4600
        if hp is None:hp=max(25,min(.59*hz(p),177)) if not hit else max(27,min(.43*hz(p),192))
        a=filt(a,hp,lp)
        if solo:
            a-=band(a,2680,1.2,.29)
            a-=band(a,4980,1.7,.22)
        if c=='pf':
            a-=band(a,2450,1.37,.24)
        measured=scale(a,'hit' if short else 'avg')
        normal=measured**.83*t.amp**.17
        a/=max(t.amp*.16,normal)
        # Avoid a hard gate when finishing on a naturally decayed note.
        r=min(rel,dur*.6) if len(a)>=n-2 else min(.055,len(a)/SR*.25)
        fade(a,atk,r)
        if not short and not leg and isinstance(expr,(float,int)) and d>.30 and not hit:
            expr=[.92,1.,self.r.uniform(.88,1.03),.82]
        self.place(b,a,g,pan,room,hall,void,dt-before+self.r.normal()*swing,width,None,expr,early,far,voice=('note',ins))
    def perc(self,b,k,g,pan=0.,speed=1.,dur=None,rel=None,dt=0.,room=.19,hall=.32,void=.04,width=.7,hp=25,lp=None,cut=0.,attack=.001,reverse=False,snap=True,shape=1.,far=0.,early=None):
        if g<=-121:return
        t=percs[k];off=max(0.,t.first-.027)+cut
        if dur is None:dur=min((t.dur-off)/speed,14.)
        a=samples(t,off,dur,speed)
        if not len(a):raise RuntimeError(k)
        a=filt(a,hp,lp)
        if reverse:
            a=a[::-1].copy()
            before=len(a)/SR-max(0,t.on-off)/speed
            attack=max(attack,min(dur*.32,.45))
        elif snap:before=max(0,min((t.on-off)/speed,.12))
        else:before=0
        fade(a,attack,rel if rel is not None else min(.48,len(a)/SR*.22))
        self.place(b,a,g,pan,room,hall,void,dt-before,width,'hit',shape,early,far,voice=('perc',k))
    def line(self,b,ins,items,g,v=.52,trans=0,dt=0.,length=.97,**opt):
        # A phrase is written as successive (pitch, beats, level trim, performance overrides).
        # Omit a field to inherit settings. A rest advances the cursor without stopping returns.
        for item in items:
            key,d,*p=item
            if key not in (None,'-'):
                adj=p[0] if p else 0.
                kw={'v':v,'dt':dt,**opt,**(p[1] if len(p)>1 else {})}
                who=kw.pop('ins',ins)
                dd=kw.pop('dur',d*length)
                self.note(b,who,midi(key)+trans,dd,g+adj,**kw)
            b+=d
        return b
    def chord(self,b,ins,keys,dur,g,**kw):
        if isinstance(keys,str):keys=keys.split()
        for i,p in enumerate(keys):
            if isinstance(p,tuple):p,adj=p
            else:adj=0.
            cur=ins if isinstance(ins,str) else ins[i%len(ins)]
            self.note(b,cur,p,dur,g+adj,**kw)
    def roll(self,b,ins,keys,spread,dur,g,cres=3.,**kw):
        if isinstance(keys,str):keys=keys.split()
        for i,p in enumerate(keys):
            k=i/max(1,len(keys)-1)
            self.note(b+k*spread,ins,p,dur-k*spread*.46,g+(k-1)*cres,**kw)
