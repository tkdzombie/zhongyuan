"""Perform the 480 second rerecording. 48 kHz, no time stretch or additional handles in delivery.
Run from the project root after compose and surround. Preserve all floating-point stems.
"""
from levels import *
from scipy.ndimage import maximum_filter1d
from scipy.interpolate import PchipInterpolator
from pathlib import Path
import csv

CUES='ABCDEFGHIJKL'
D=40*len(CUES)
SCENE=Path('cache/mix')
OUTPUT=Path('film/原声')
OUTPUT.mkdir(parents=True,exist_ok=True)
CAPTIONS={'stereo':'一灯归-电影混音-立体声','surround':'一灯归-电影混音-5.1','score':'一灯归-原创配乐','sound':'一灯归-环境与动作音效'}
def EQ(f,q,g):
    # Peaking section, unity at the two ends of the spectrum.
    a=10**(g/40);w=TAU*f/SR;c=-2.*np.cos(w);s=np.sin(w)/(2.*q)
    return np.array([1.+s*a,c,1.-s*a,1.+s/a,c,1.-s/a])/(1.+s/a)
def control(points):
    if not points:return 1.
    t,v=zip(*points)
    spline=PchipInterpolator(t,v)
    return db(np.interp(np.arange(SR*D)/SR,np.arange(0.,D+.0001,.01),spline(np.clip(np.arange(0.,D+.0001,.01),t[0],t[-1])))).astype('f')[:,None]
def lines(y,points):
    # Interpolate in dB, not linear sample gain. Subdivide by 1 s for memory.
    t,v=zip(*points)
    p=PchipInterpolator(t,v)
    m=np.arange(0,D+.0001,.001)
    q=p(np.clip(m,t[0],t[-1]))
    clock=np.arange(SR)/48.
    grid=np.arange(1001)
    for i in range(D):
        g=db(np.interp(clock,grid,q[i*1000:i*1000+1001])).astype('f')
        y[i*SR:i*SR+SR]*=g[:,None]
def readlayer(layer,channels,includes,attenuate=True):
    y=np.zeros((D*SR,channels),'f')
    for i,cue in enumerate(CUES):
        for part,trim in includes:
            path=SCENE/f'{layer}_{cue}.6.wav' if channels==6 else CACHE/f'{layer}_{cue}.{part}.wav'
            a,sr=sf.read(path,dtype='float32',always_2d=True)
            assert a.shape==(count(64),channels) and sr==SR
            paste(y,a*db(trim),count(40*i-HANDLE))
    if layer=='score':
        # Small right-side bias in the sampled hall. Rebias the pair, keeping instrument positions.
        y[:,0]*=db(.17);y[:,1]*=db(-.17)
        if attenuate:
            lines(y,[(0.,.63),(9.,.81),(15.,.31),(35.,.1),(78.,.09),(103.,.0),(119.,-.09),
               (135.,-.12),(153.,-.127),(163.,.0),(176.,.36),(198.,-.06),(203.,-.27),(218.,-.03),
               (231.,-.31),(237.,.0),(255.,.61),(277.,.37),(285.,.0),(299.,-.21),(307.,.0),
               (310.,-.16),(317.,.0),(329.,-.09),(340.,-.46),(342.,.0),(351.,-.19),(355.,-.19),
               (360.,-.41),(365.,-.74),(366.,.34),(367.4,.31),(368.9,-.21),(373.,-.31),(383.,-.14),
               (389.,-.19),(390.7,-.5),(391.49,-1.91),(392.61,-1.37),(393.34,.0),(399.91,.0),
               (401.,-.11),(403.37,-.681),(404.67,-.29),(408.,.0),(413.,.09),(417.,-.06),(424.,-.28),
               (425.17,-1.16),(427.,-.43),(428.,.0),(432.,.47),(438.,.31),(443.,.27),(451.,.07),(454.,.0),
               (458.,.49),(466.,.41),(470.,.0),(475.,-.09),(480.,.0)])
    elif attenuate:
        lines(y,[(0.,-.24),(7.,-.09),(10.37,-.11),(15.,.31),(28.,.74),(37.,.63),(39.71,1.64),
             (41.5,.81),(53.,.77),(56.,1.04),(62.,.47),(71.,.0),(76.,-.31),(81.,.0),(89.,.37),
             (97.,.71),(106.,1.19),(116.,.67),(120.,1.03),(130.,.97),(135.,.41),(142.,.73),(146.7,1.14),
             (158.,.37),(163.,1.24),(167.,.77),(181.,.14),(192.,1.13),(198.,.53),(202.,1.14),(215.,.97),
             (227.,.33),(231.,.24),(235.,.67),(240.,.0),(247.,.14),(258.,.0),(275.,-.14),(281.,.37),
             (290.,.79),(295.,-.07),(306.,.26),(310.,.89),(312.,.0),(313.86,-1.73),(315.,-.27),(321.,.34),
             (326.,-.73),(331.,.06),(338.,.61),(342.,.0),(345.,1.13),(349.,.63),(351.96,1.16),(353.,.51),
             (355.,.0),(359.,.47),(364.84,1.16),(365.73,.11),(366.74,-.51),(368.,.34),(373.75,.86),
             (375.5,-.147),(381.,.34),(387.,.36),(389.,.16),(391.67,.81),(393.,.41),(399.,.64),
             (403.41,1.41),(405.,1.07),(407.81,-.36),(410.,.71),(413.,.54),(418.,-.21),(421.,.0),(425.,1.23),
             (427.,.49),(429.,-.41),(431.,-.29),(433.94,-.24),(436.,-.87),(439.9,-.26),(441.5,.61),
             (446.,-.64),(451.17,-1.47),(453.17,-1.61),(454.166,-.7),(457.,-.47),(461.,.13),
             (467.,.33),(469.,.61),(473.,.81),(477.,.33),(478.33,-1.),(480.,-.83)])
    return y
def polish(y,variant):
    # Mild resonant bass, lower-mid masking, presence and air. No multiband compression on the score.
    if variant=='sound':
        bands=[EQ(89,.68,.71),EQ(337,.81,-.31),EQ(4730,.71,-.23)]
    else:
        bands=[EQ(76,.87,1.24),EQ(428,.77,-1.07),EQ(844,1.33,-.37),EQ(2770,.83,.614),EQ(7410,.59,1.43)]
    sos=np.vstack([sig.butter(2,20.,fs=SR,btype='highpass',output='sos'),*bands])
    for i in range(y.shape[1]):
        if i==3:continue
        y[:,i]=sig.sosfilt(sos,y[:,i])
    fade(y,.033 if variant!='score' else .023,.714 if variant=='score' else .619)
    return y
def peaktrace(x):
    # Per-millisecond true peak at fourfold oversampling, linked on all channels.
    # Guard material on both sides of every chunk avoids resampler boundary artifacts.
    a=np.empty(len(x)//48,'f')
    for k in range(0,len(x),5*SR):
        i=max(0,k-1024);j=min(k+5*SR,len(x))
        y=x[i:j+1024]
        u=soxr.resample(y,SR,4*SR,quality='VHQ')[(k-i)*4:(j-i)*4]
        a[k//48:j//48]=abs(u.reshape(-1,192*x.shape[1])).max(axis=1)
    return logamp(a)
def guard(x,ceiling):
    pk=peaktrace(x)
    amt=pk-ceiling
    # 0.6 dB soft knee and a short transparent lookahead. 2 ms hold, variable 120-260 ms release.
    red=np.clip(amt+.3,0.,.6)**2/1.2+np.maximum(0.,amt-.3)
    maxi=maximum_filter1d(red,size=5,mode='nearest')
    for f in np.where(red>0.)[0]:
        a=red[f];t=127+min(153,round(67*a))
        i=max(0,f-10);j=min(len(red),f+t)
        up=(f-np.arange(i,f))/9.
        down=(np.arange(f,j)-f)/t
        env=np.concatenate((1.-smooth((up-.124)/.937),np.exp(-down*4.6)*(1.-smooth((down-.84)/.16))))*a
        maxi[i:j]=np.maximum(maxi[i:j],env)
    coefficients=np.array([.11,.27,.31,.21,.10])
    reduction=np.convolve(maxi,coefficients,mode='same')
    grid=np.arange(1001)
    points=np.arange(SR)/48.
    reduction=np.pad(reduction,(0,1),mode='edge')
    for i in range(D):
        block=reduction[i*1000:i*1000+1001]
        if not block.any():continue
        x[i*SR:(i+1)*SR]*=db(-np.interp(points,grid,block))[:,None].astype('f')
    return float(pk.max()),float(reduction.max()),float(np.mean(reduction>.05))
def quantize(x,path):
    nch=x.shape[1]
    rng=np.random.default_rng(67311)
    with sf.SoundFile(path,'w',SR,nch,format='WAVEX' if nch>2 else 'WAV',subtype='PCM_24') as out:
        for j in range(0,len(x),SR):
            part=x[j:j+SR]
            dither=(rng.random(part.shape)-rng.random(part.shape))
            result=np.rint(part.astype('d')*8388608.+dither).astype('int32')
            assert np.max(abs(result))<8388608
            if j==0:result[0]=0
            if j+len(part)>=len(x):result[-1]=0
            out.write(result<<8)
def master(variant):
    nch=6 if variant=='surround' else 2
    trim=[('surround',0.)] if nch==6 else [('direct',0.),('space',-.13 if variant!='sound' else 0.)]
    if variant=='sound':y=readlayer('sound',nch,trim,False)
    else:
        y=readlayer('score',nch,trim,variant!='score')
        if variant!='score':y+=readlayer('sound',nch,trim)
    polish(y,variant)
    # Keep a little more peak-to-average headroom on the discrete print.
    target={'stereo':-15.9,'surround':-19.41,'score':-16.63,'sound':-26.11}[variant]
    limit=-1.81 if variant=='stereo' else -1.93
    before=integrated(weighted(y))
    y*=db(target-before)
    pk,red,job=guard(y,limit)
    print(variant,'pre',round(before,2),'pre true peak',round(pk,2),'max GR',round(red,2),'active',round(job,5),flush=True)
    dest=OUTPUT/(CAPTIONS[variant]+'.wav')
    temp=SCENE/(variant+'.wav')
    quantize(y,temp)
    del y
    z,sr=sf.read(temp,dtype='float32',always_2d=True)
    assert sr==SR and z.shape==(23040000,nch) and np.isfinite(z).all()
    info,flow=status(z,over=4)
    print(variant,fmt(info),flush=True)
    print('RMS',logamp(np.sqrt(np.mean(z.astype('d')**2,axis=0))).round(2),flush=True)
    assert max(info['peak'])< -1.35 and abs(info['LUFS']-target)<.15
    info['master']={'source':before,'peak_before':pk,'guard':red,'fraction':job}
    info['channels']=nch
    Path('log/'+variant+'_level.json').write_text(json.dumps(info,indent=1))
    np.save(SCENE/(variant+'_final.npy'),flow)
    temp.replace(dest)
    return dest
if __name__=='__main__':
    for variant in sys.argv[1:] or CAPTIONS.keys():
        print('MIX',variant,flush=True)
        master(variant)
