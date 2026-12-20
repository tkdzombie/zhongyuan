"""An alternate static-listener binaural print of the 8-minute feature.
Replays individual sound-design events, each with a path in camera coordinates.
Requires the stereo float stems created by compose.py. See assets/ears/NOTICE.
"""
from stage import *
from importlib import import_module
from collections import Counter
import mastermix as mm
import pinna as ear
import argparse,hashlib
EAR=Path('cache/binaural')
EAR.mkdir(exist_ok=True,parents=True)
LEAF='一灯归-耳机空间混音.wav'
def energy(x):return float(np.mean(x*x,dtype='d'))
def match_level(v,ref,mix=1.,bound=3.5):
    g=10.*math.log10(max(1.e-19,energy(ref))/max(1.e-19,energy(v)))
    return v*float(db(np.clip(g*mix,-bound,bound)))
def pair(x,angles):
    return sum(ear.still(np.ascontiguousarray(x[:,q]),*position)for q,position in enumerate(angles))
def ambience(x,layer,index):
    # Keep the orchestra stable as the camera moves. The room carries reflections
    # outside of the screen. Preserve the 3 distinct decays of the performed sends.
    if not np.any(x):return x
    if layer=='score':
        back=pair(x,[(-121,21),(121,21)])
        return match_level(x*.783+back*.393,x)
    left=-106-((index*7)%27);right=114+((index*11)%23)
    rear=pair(x,[(left,17),(right,27)])
    return match_level(x*.596+rear*.713,x)
def to_pan(p,v):
    return np.full(v.shape,p) if np.ndim(p)==0 else np.interp(v,np.linspace(0.,1.,len(p)),p)
def field_voices(name,params,i):
    if name=='weather':
        a=params[0]
        if a in ('roof','rain'):return ((-80,57),(88,63))
        if a in ('river','sea','fall'):return ((-89,-31),(78,-28))
        if a in ('lane','room'):return ((-94,10),(115,14))
        if a in ('deep','earth'):return ((-100,-25),(105,-21))
        if a in ('wind','torch'):return ((-118,29),(103,19)) if i%2 else ((-61,42),(75,28))
        return ((-83,18),(92,14))
    if name=='fireflies':return ((-69,37),(82,46))
    if name=='crowd':return ((-104,3),(91,8))
    if name=='soil':return ((-60,-47),(74,-42))
    return None
def plot(letter,b,voice,p,u,n,seconds):
    """Return angle to right, elevation, artistic trim in dB and trajectory description."""
    tag,*args=voice
    z=(1 if p[-1]>0 else -1) if abs(p[-1])>.03 else (-1)**n
    g=0.
    center=1.-(u*2.-1.)**2
    if tag=='train':
        lead,travel,near=args
        # Nearest point at exactly the pre-existing rail transient. The pass in
        # the window and the later inverted reflection are on opposite sides.
        delta=u*seconds-lead
        if near<.38:
            return -45*z+94*z*smooth(.51+delta/travel),13 if letter!='C' else -25,.4,'distant train'
        radius=.17+(1.-near)*.73
        turn=90.+np.degrees(np.arctan(delta/radius))
        elev={'K':-44,'F':17,'J':24 if b>8 else -7,'A':-31}.get(letter,-5.)
        return z*turn*(.81+.15*near),elev*(.48+.52/(1+(delta/.55)**2)),1.24,'passing train'
    if tag=='passby':
        cp,style,power=args
        a=np.arctan((u-cp)/(.129 if style in ('edge','cloth') else .19))*2/math.pi
        # Differentiate a departure behind the listener from a crossing in front.
        if letter=='J' and 80<=b<90:
            time=(b-80)/10+(u-cp)*seconds/4.166667
            return -132+350*time,24+24*np.sin(time*math.pi),1.36,'dragon arc'
        if letter=='J' and 11.7<b<11.95:return -88-93*a,34+16*center,1.2,'other train'
        if letter=='J' and 65.9<b<71.5:
            return 106*p,8+(b-66)*9+16*a,1.37,'scales rising'
        if letter=='I' and b>18 and b<44:
            return z*(71+87*a),26+38*(1.-a*a),1.85,'wing overhead'
        if letter in 'AGL' or (letter=='K' and b>43.9):
            return 62*p,-5+12*center,.3,'paper nearby'
        if letter=='C' and b>60:return 70*p,23-88*u,1.4,'through water'
        if style=='edge' or (n%4==2 and style in ('wide','cloth','air')):
            return z*(79+91*a),(-8 if letter in 'BCEF' else 14)+9*math.sin(n*7.)+16*center,1.13,'fly past'
        return 104*p+z*11*a,(26 if style in ('light','cloth')else 8)*center+8*math.sin(7*n),.69,'crossing'
    if tag=='rustle':
        kind=args[0]
        if letter in 'IJ' and kind=='pages':
            height=28+34*(n%7)/6
            return z*(11+139*smooth(u)),14+height*center,1.86,'crane flock'
        if kind=='fold' and (letter in 'IK' and (letter!='K' or b<44)):
            return 89*p+12*z*(u-.5),23+18*center,1.41,'wing'
        if letter=='H' or letter=='I' or (letter=='K' and b<30):
            return 109*p,23+25*center,.84,'silk'
        return 59*p,-12+8*center,.53,'paper'
    if tag=='brasscry':
        return np.interp(u,[0,.13,.46,.76,1],[9,2,-11,-49,-98]),12+23*center,1.18,'dragon breath'
    if tag=='throat':
        if letter=='J' and b>85:return 120-228*smooth(u),23+22*center,1.3,'dragon turn'
        return p*97,17+31*smooth(u),.86,'resonance'
    if tag=='thunder':return 105*p+z*66*smooth(u),29+35*center,.74,'thunder'
    if tag=='rift':
        pitch=-49+112*smooth(u)
        if not args[0]:pitch=-pitch
        return 74*p,pitch,.92,'between shores'
    if tag=='bronzewall':return 31*p,14+21*smooth(u),.33,'bronze'
    if tag=='spray':
        if args[0]=='torch':return 104*p,36*smooth(u),.81,'embers'
        return 86*p,-32+37*center,.67,'water spray'
    if tag=='procession':return p*112,-26+n%8,.74,'footsteps'
    if tag=='jewels':return p*90,31 if letter in 'HK' else 17,.6,'jewels'
    if tag=='chain':return 96*p,-13+35*center,.92,'chains'
    if tag=='sheen':return 87*p,23+36*u,.96,'high reflections'
    if tag=='firstbirds':return 115*p,27+16*u,.74,'dawn'
    if tag in ('sparks','grating','metal'):return 81*p,3+16*center,.81,'metal'
    if tag=='tick':return -41.,7.,0.,'clock'
    if tag=='grain':return 49*p,-8. if letter=='K' else -21.,.34,'rice'
    if tag=='drop':return 78*p,-29. if letter in 'CBK' else 1.,.66,'water drop'
    if tag in ('perc','note'):return 65*p,6. if letter not in 'EFJ' else 26.,.42,'resonant'
    return 71*p,1.,0.,'near screen'
class Camera(Pit):
    def __init__(self,index):
        super().__init__(index,layer='sound')
        self.bus=np.zeros_like(self.dry)
        self.side=np.zeros_like(self.dry)
        self.early=np.zeros_like(self.dry)
        self.counts=Counter();self.refs=[]
    def route(self,voice,b,i,x,pan,far,early):
        name=voice[0];self.counts[name]+=1
        n=self.counts[name]
        if early is not None:
            d,g=early
            paste(self.early,x[:,::-1]*g,i+count(d))
        if far:x=x*(1.-far)
        if name=='sub':
            paste(self.bus,x,i)
            return
        angles=field_voices(name,voice[1:],n)
        pos=40*self.ind+i/SR-HANDLE
        if angles:
            signal=pair(x,angles)
            out=match_level(signal,x,.91,3.3)
            paste(self.bus,out,i)
            self.refs.append([round(pos,5),name,round(len(x)/SR,4),'field',angles])
            return
        # Orthogonal projection onto the original panning vector. For a
        # point source the residual is zero. Preserve non-coherent stereo
        # material as a separate room-width contribution.
        p=(np.clip(pan,-1.,1.)+1.)*(PI*.25)
        c,s=np.cos(p),np.sin(p)
        mono=(c*x[:,0]+s*x[:,1]).astype('f')
        side=(s*x[:,0]-c*x[:,1]).astype('f')
        if np.max(np.abs(side))>1.e-6:
            paste(self.side,np.stack((side*s,-side*c),axis=1).astype('f'),i)
        u=ear.direction_times(len(x));az,el,g,tag=plot(self.name,b,voice,to_pan(pan,u),u,n,len(x)/SR)
        if np.ndim(az)==0 and np.ndim(el)==0:out=ear.still(mono,az,el)
        else:out=ear.move(mono,az,el)
        sigref=mono*.70710678
        out=match_level(out,sigref,.82,3.21)*db(g)
        paste(self.bus,out,i)
        def limits(v):return [round(float(z),2) for z in np.interp([0.,.25,.5,.75,1.],u,np.broadcast_to(v,u.shape))]
        self.refs.append([round(pos,5),name,round(len(x)/SR,4),tag,limits(az),limits(el)])
    def print(self):
        ready=self.bus
        if self.early.any():
            bounce=pair(self.early,[(-122,25),(123,25)])
            ready+=match_level(bounce,self.early,.9)
        if self.side.any():
            scatter=pair(self.side,[(-87,12),(88,12)])
            ready+=match_level(scatter,self.side,.86)
        return ready
def render(label):
    index=ord(label)-65
    x=Camera(index)
    import_module('sound_'+label.lower()).play(x)
    expected,sr=sf.read(str(x.stem())+'.direct.wav',dtype='float32')
    assert sr==SR and np.array_equal(expected,x.dry),f'{label} dry performance mismatch'
    track=x.print()
    assert np.isfinite(track).all()
    sf.write(CACHE/f'sound_{label}.point.wav',track,SR,'FLOAT')
    for key in ('sound','score'):
        space,sr=sf.read(CACHE/f'{key}_{label}.space.wav',dtype='float32')
        assert sr==SR and space.shape==x.dry.shape
        sf.write(CACHE/f'{key}_{label}.room.wav',ambience(space,key,index),SR,'FLOAT')
    result=dict(reel=label,objects=dict(x.counts),paths=sorted(x.refs),source_dry_matches=True,
        change_db=round(10.*math.log10(energy(track)/energy(expected)),4),wall=round(time.perf_counter()-x.tmark,1))
    (EAR/(label+'.json')).write_text(json.dumps(result,ensure_ascii=False,separators=(',',':')))
    print(label,sum(x.counts.values()),'objects',len(x.refs),'paths',result['change_db'],'dB',result['wall'],'s',flush=True)
def summary():
    reels=[json.loads((EAR/(k+'.json')).read_text()) for k in mm.CUES]
    paths=[v for r in reels for v in r['paths']]
    return dict(total=sum(sum(r['objects'].values())for r in reels),paths=len(paths),counts=dict(Counter(v[3]for v in paths)),
        dry_checks=sum(int(r['source_dry_matches']) for r in reels),hrir='SADIE II D1 / 48 kHz / 256 tap / University of York',
        block=256,hop=128,origin=110)
def mix():
    metrics=summary()
    a=mm.readlayer('sound',2,[('point',.13),('room',-.31)])
    b=mm.readlayer('score',2,[('direct',0.),('room',-.13)])
    # Leave space for the nose of the train, the near wing and the resonating bronze.
    # All knots are programme seconds. The solo returns to its baseline between moves.
    mm.lines(b,[(0.,0.),(49.84,0.),(51.22,-.23),(52.31,-1.25),(52.62,-1.31),(53.25,-.46),
                (54.56,0.),(327.,0.),(329.94,-.53),(333.74,-.66),(335.9,0.),(371.83,0.),
                (373.74,-.71),(375.11,0.),(480.,0.)])
    mm.lines(a,[(0.,0.),(49.97,0.),(51.28,.63),(52.31,1.64),(52.73,1.69),(54.24,.36),(54.87,0.),
                (328.1,0.),(330.,1.34),(333.9,1.43),(335.94,.25),(337.,0.),(480.,0.)])
    mm.lines(a,[(0.,.2),(39.,.39),(50.,1.3),(57.,.66),(106.,.56),(145.,.71),(170.,.8),(204.,.7),(216.,1.15),(224.,.8),(242.,.26),(258.,.51),(284.,.27),(309.,.5),(323.,.83),(331.,2.1),(342.,1.64),(353.,.99),(364.,1.1),(371.,1.4),(379.,1.1),(388.,1.4),(391.,.44),(394.,1.13),(403.,.74),(415.,.86),(424.,1.23),(427.,.67),(431.,.57),(434.,.46),(438.,.37),(451.,.4),(480.,.39)])
    a+=b;del b
    mm.polish(a,'stereo')
    a*=db(-16.65-mm.integrated(mm.weighted(a)))
    peak,red,t=mm.guard(a,-1.95)
    mm.quantize(a,EAR/'binaural.wav')
    media,s=sf.read(EAR/'binaural.wav',dtype='float32')
    assert media.shape==(23040000,2) and s==48000
    levels,w=mm.status(media,4);print(mm.fmt(levels),'GR',red,'duty',t,flush=True)
    assert max(levels['peak'])<-1.4 and abs(levels['LUFS']+16.65)<.16
    metrics.update(levels=levels,limiting=dict(before=peak,reduction=red,duty=t))
    with (EAR/'binaural.wav').open('rb')as f:metrics['sha256']=hashlib.file_digest(f,'sha256').hexdigest()
    print(metrics,flush=True)
    (EAR/'mix.json').write_text(json.dumps(metrics,indent=2))
if __name__=='__main__':
    parser=argparse.ArgumentParser()
    parser.add_argument('sections',nargs='?',default='')
    parser.add_argument('--mix',action='store_true')
    args=parser.parse_args()
    for label in args.sections:render(label)
    if args.mix:mix()
