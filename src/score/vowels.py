"""An untexted choir. Individual virtual singers have different mouths, timing and intonation."""
from modes import *
from prepare import hz,midi
# formant centre, bandwidth, relative peak
VOWELS={
 'u':[(319,78,1.),(725,117,.58),(2380,145,.083),(2830,175,.119),(3390,191,.048)],
 'o':[(477,95,1.),(888,122,.64),(2470,169,.083),(2890,158,.142),(3410,184,.081)],
 'a':[(720,115,1.),(1106,133,.83),(2440,184,.176),(2850,169,.231),(3410,218,.114)],
 'e':[(566,105,1.),(1740,138,.42),(2380,160,.21),(2830,199,.21),(3470,207,.098)],
 'i':[(293,65,1.),(1970,126,.48),(2500,155,.245),(2910,157,.24),(3450,213,.119)],
 'm':[(242,58,1.),(1010,91,.143),(1760,141,.048),(2670,144,.053),(3310,220,.031)]
}
def timbre(f,formants,scale,power,soprano,tone):
    # Glottal roll-off, lip radiation and the resonances of a resonant column of air.
    x=f/scale
    v=.057*(1./(1.+x/525))**1.75
    for i,(fc,q,a) in enumerate(formants):
        u=(x-fc)/((q+tone*(.18 if soprano else .10))*.67)
        gain=a*power**(.37*i)
        v+=gain/(1.+u*u)
    return v*(440./(x+205.))**.71/(1.+(x/5550)**2)
def group(rng,key,d,syll='oa',count_people=7,force=.63,gender=None,consonant=.11,port=None):
    p=midi(key);f=hz(p)
    female=p>=59 if gender is None else gender=='f'
    lead=.09;trail=.33
    t=sec(d+trail+lead)
    result=np.zeros((len(t),2),'f')
    rnd=(rng.uniform(-1.2,.8)+np.arange(count_people))/count_people
    for i in range(count_people):
        mouth=(1.155 if female else .975)*rng.uniform(.941,1.064)
        if f>450:mouth*=1.+(f-450)*.00032
        breath=rng.uniform(.022,.084)
        full=min(.43,.21*d)*rng.uniform(.68,1.13)+.035
        u=t-breath
        age=smooth(u/(full*.8+.01))
        flux=changed(t,rng,4.7)
        fr=rng.uniform(4.58,5.91)+.154*flux
        phi=np.cumsum(fr,dtype='d')*TAU/SR+rng.uniform(0,TAU)
        flutter=np.sin(phi).astype('f')
        wander=changed(t,rng,2.4)
        cents=rng.uniform(-14.,14.)-rng.uniform(6,52)*np.exp(-np.maximum(0,u)*17.)
        cents+=wander*5.3+flux*2.25+flutter*(rng.uniform(11.,33.)*smooth((u-.10)/.39)+5)
        if port is not None:cents+=curve(t,port)
        phase=np.cumsum(f/SR*np.exp2(cents/1200),dtype='d')
        a,b=syll[0],syll[-1]
        strength=force*rng.uniform(.96,1.08)+.06
        # A slightly asymmetric opening glottis and independent phases above the first resonance.
        rows=[]
        for h in range(1,min(78,int(9100/f)+1)):
            lo=timbre(f*h,VOWELS[a],mouth,strength,female,f)
            hi=timbre(f*h,VOWELS[b],mouth,strength,female,f)
            bias=((.54+.32*strength) if h>4 else 1.)*rng.uniform(.91,1.09)
            rows.append([h,.06+min(h*.028,.27)+rng.uniform(-.06,.06),lo*bias,hi*bias,1,1])
        w=smooth((u-min(.22*d,.37)*rng.uniform(.5,1.4))/(min(.52*d,1.45)+.085))
        x=bank(phase,rows,w)
        amp=rms(x)
        x/=max(1.e-7,amp)
        air=unit(filt(rng.standard_normal(len(t),dtype='f'),560 if not female else 1430,8400))
        breathiness=.019+.027*(1.-force)
        x=x*(1.+.046*flutter+.025*flux)+air*(breathiness+consonant*np.exp(-np.maximum(u,0)/.089))
        release=rng.uniform(.12,.31)
        x*=age*smooth((d+lead+release-t)/(release+.08))*(1.+.045*wander+.034*flux)
        x*=rng.uniform(.77,1.13)
        pan=np.clip((i-.5*(count_people-1)+rng.uniform(-.72,.72))/(count_people+1)*1.51,-.83,.83)
        result+=pan2(x,pan,1)
    return fade(result,.005,.071)
