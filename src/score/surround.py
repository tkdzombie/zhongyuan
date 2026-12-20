"""Native multichannel render of the performances. PCM order L R C LFE Ls Rs.
The seven buses in this session are driven directly from the instruments and effects.
No channel is synthesised from a completed stereo master.
"""
from stage import *
from collections import Counter
from importlib import import_module
from levels import integrated,weighted

SCENE=Path('cache/mix')
SCENE.mkdir(parents=True,exist_ok=True)

class Dome(Pit):
    def __init__(self,index,layer):
        super().__init__(index,layer=layer)
        self.field=np.zeros((self.length,6),'f')
        self.lows=np.zeros(self.length,'f')
        self.objects=Counter()
        self.routes=[]
    def route(self,voice,b,i,x,pan,far,early):
        name,*param=voice
        self.objects[name]+=1
        count_=self.objects[name]
        # Coefficients are amplitude, not decibels. Spill of the dry source into the side-rear
        # pair is used only where it is part of the scene. The hall has independent late paths.
        centre=0.; side=.0; bass=.0; air=.0; shift=(.017,.024)
        length=len(x)
        if name=='note':
            instrument=param[0]
            if instrument in ('pf','hu','qin','pi','zheng'):
                centre={'pf':.193,'hu':.343,'qin':.297,'pi':.113,'zheng':.107}[instrument]
            elif instrument in ('cup','stone','bowl','bell','wind','gl'):
                centre=.31 if self.layer=='sound' else .146
                air=.196 if instrument in ('bell','wind','bowl') else .127
            elif instrument=='ch':
                air=.147
            elif instrument in ('tu','tb','cb','vc','hn','ob','fl'):
                centre=.137 if instrument=='vc' else .083
        elif name=='sub':bass=.157;centre=.106
        elif name=='drum':bass=.209 if 'giant' in param else .116; centre=.232
        elif name=='perc':
            k=param[0].lower()
            if 'gong' in k or 'cymb' in k or 'belltree' in k:air=.187
            if 'ethnic' in k or 'bdrum' in k:centre=.156;bass=.097
            if self.layer=='sound':air=.143;centre=.117
        elif name in ('breath','reed'):centre=.264
        elif name=='luo':centre=.167;air=.12
        elif name=='passby':
            center,style,weight=param
            # The fly-by crosses the listening position near the loudest point. A separate
            # path shifts from rear to front when the camera overtakes the object.
            u=np.linspace(0.,1.,length,dtype='f')
            outward=count_%5 not in (1,4)
            if self.name in 'IJ' and style=='edge':outward=count_%2==0
            traverse=smooth((u-center+.173)/.486)
            if not outward:traverse=1.-traverse
            side=(.074+.889*traverse) if length>16500 else (.06+.553*traverse)
            if self.name in 'AGL' and style=='cloth':side*=.37
            if self.name in 'KL' and b>44.:side*=.377
            if style in ('wide','mud') and weight>1.31:bass=.117
            centre=.16
        elif name=='train':
            lead,travel,near=param
            u=(np.arange(length,dtype='f')/SR-lead)/travel
            approach=smooth((u+.071)/.47)
            if self.name in 'AJ' and b<8.:approach=1.-approach
            side=(.151+.797*approach)*(.38+.62*near)
            centre=.237;bass=.193
            air=.087
        elif name=='weather':
            side=.437 if param[0] in ('roof','room') else .491
            air=.26;shift=(.039,.057)
        elif name in ('grain','tick','drop'):
            centre=.774 if name=='grain' else .573 if name=='drop' else .174
            if name=='drop' and self.name=='A' and b<6.:side=(count_%3)*.229
        elif name=='firstbirds':
            side=.71 if count_%3 else .23
        elif name in ('soil','jewels','rustle','procession','sparks'):
            # Random spread without changing the performance's random stream.
            u=(count_*133%307)/307.
            if self.name in 'BDEFIJ' and u>.521:side=.247+.61*u
            elif name in ('jewels','sparks'):side=.14+.43*u
            elif name=='soil':side=.28+.417*u
            elif name=='rustle' and self.name in 'HK' and b<37.:side=.14+.41*u
            else:centre=.36
        elif name in ('thunder','crush','bronzewall'):
            if name=='thunder':
                u=np.linspace(.0,1.,length,dtype='f')
                side=.127+.699*smooth((u-.01)/.47)
                if count_%4==1:side=.743-.564*smooth(u/.31)
                air=.237;bass=.291
            elif name=='bronzewall':centre=.369;air=.213;bass=.286
            else:centre=.364;air=.24;bass=.24
        elif name in ('chain','metal','grating'):
            side=.363 if count_%3==0 else .117
            air=.161;centre=.284
            if name=='grating':bass=.147
        elif name in ('throat','brasscry'):
            side=.057+.693*smooth((np.linspace(.0,1.,length,dtype='f')-.43)/.51)
            centre=.61 if name=='brasscry' else .47
            air=.269;bass=.256
        elif name in ('crowd','sheen','fireflies'):
            side=.596 if name=='crowd' else .387+.271*(count_%2)
            air=.236
        elif name=='spray':
            side=.16+.61*smooth(np.linspace(.0,1.,length,dtype='f')/.87)
            air=.163
        elif name=='rift':
            u=np.linspace(0.,1.,length,dtype='f')
            side=.073+.83*smooth((u if not param[0] else 1.-u)*1.16)
            air=.139;bass=.239
        else:centre=.269;air=.16
        self.project(x,i,pan,far,early,side,centre,bass,air,shift)
        if name in ('train','passby','rift','thunder','grain','brasscry','bronzewall','drop'):
            self.routes.append([round((i/SR-HANDLE)+40.*self.ind,5),name,round(length/SR,4),
               round(float(np.min(side)),4),round(float(np.max(side)),4),centre,bass])
    def project(self,x,i,pan,far,early,side,centre,bass,air,shift):
        # Equal-energy field. Reduce correlated spill on a centred mono fold, keep all bass
        # in main channels for theatres whose downmix omits the LFE.
        if early is not None:
            lag,strength=early
            paste(self.field[:,4:],x[:,::-1]*(strength*.94),i+count(lag))
            paste(self.field[:,:2],x[:,::-1]*(strength*.39),i+count(lag*.73))
        if air:
            for j,dt in enumerate(shift):
                paste(self.field[:,4+j],x[:,1-j]*air,i+count(dt))
        if far:x=x*(1.-far)
        if bass or centre:
            m=(x[:,0]+x[:,1])*.707107
            if bass:paste(self.lows,m*bass,i)
        if np.isscalar(side):
            surround=float(side)
            front=math.sqrt(1.-surround*surround)
        else:
            surround=side[:,None];front=np.sqrt(1.-surround*surround)[:,0]
        if np.any(side):paste(self.field[:,4:6],x*surround,i)
        if centre:
            c=centre*(1.-np.minimum(np.abs(pan),1.0)**1.57)
            paste(self.field[:,2],m*c*front,i)
            front=front*np.sqrt(1.-c*c)
        paste(self.field[:,:2],x*(front[:,None] if np.ndim(front) else front),i)
    def render6(self):
        base=str(SCENE/f'{self.layer}_{self.name}')
        # The dry reference validates that assigning trajectories preserved all original takes.
        dry,sr=sf.read(str(self.stem())+'.direct.wav',dtype='float32')
        assert sr==SR and np.array_equal(dry,self.dry), f'performance mismatch {base}: {np.max(abs(dry-self.dry))}'
        for j,y in enumerate(self.sends):
            if y.any():
                self.field[:,:2]+=reverb(y,j)*[.881,.811,.71][j]
                self.field[:,4:]+=reverb(y,j,3)*[.391,.519,.701][j]
        self.field[:,3]=sig.sosfiltfilt(sig.butter(4,[21,89],fs=SR,btype='bandpass',output='sos'),self.lows)
        sf.write(base+'.6.wav',self.field,SR,'FLOAT')
        js={'order':'FL FR FC LFE LS RS','objects':self.objects,'entries':self.routes}
        Path(base+'.6.json').write_text(json.dumps(js,ensure_ascii=False,indent=1))
        print(self.name,self.layer,sum(self.objects.values()),'objects - peak',logamp(abs(self.field).max(axis=0)).round(1),'sec',round(time.perf_counter()-self.tmark,1),flush=True)
def run(label):
    for layer in ['sound','score']:
        x=Dome(ord(label)-65,layer)
        import_module(('music_' if layer=='score' else 'sound_')+label.lower()).play(x)
        x.render6()
        del x
if __name__=='__main__':
    for label in sys.argv[1]:run(label)
