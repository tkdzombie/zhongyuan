"""Voicing the lantern dragon. Two non-synchronous glottal sources, jaw-dependent formants, escaping flame."""
from beyond import *
def bronzewall(x,b,g):
    # Metal bell divided into two elliptical modes, a mallet and a hard strike through the wood.
    r=x.r
    d=6.84
    t=sec(d); a=np.zeros((len(t),2),'f')
    for idx,(f,level,dec) in enumerate(((.499,.87,1.18),(1.,1.,1.),(1.492,.54,.93),(1.947,.83,.87),(2.713,.41,.74),(3.61,.45,.61),(4.09,.234,.52),(5.286,.317,.49),(6.014,.24,.39),(8.17,.32,.287),(9.39,.19,.24),(11.03,.19,.23),(13.12,.27,.139),(15.31,.21,.11),(18.39,.19,.09),(23.71,.17,.073),(27.71,.15,.04),(35.13,.14,.027),(43.27,.09,.023))):
        phase=r.random()*TAU
        for side in [-1,1]:
            freq=f*146.83+r.uniform(.17,.79)*side*f**.61
            wave=np.sin(TAU*freq*t.astype('d')+phase+side*.24)*level
            wave*=np.exp(-3.17*t/(dec*d))*smooth(t/(.0036+.0044*dec))
            a+=pan2(wave,side*(.21+.33*(1-dec)),1.)
    x.place(b,fade(a,.001,.47),g,-.07,.18,.56,.36,mode='hit',early=(.257,.213),voice=('bronzewall',))
    x.drum(b,g-2.16,'lo',pan=.18,tun=.437)
    x.perc(b,'susCymb1-hit-bell_fff',g-6.21,pan=-.23,speed=.382,dur=2.371,hall=.54,void=.23)
    x.perc(b,'Anvil_Hit1_v2_Sum',g-8.41,pan=.21,speed=.317,dur=1.3,hall=.57,void=.26)
    x.place(b,membrane(r,78.3,2.47,.847),g-2.67,.061,.17,.53,.26,.003,mode='hit',voice=('bronzewall',))
def brasscry(x,b,g):
    r=x.r
    d=2.365
    t=sec(d);a=t/d
    aperture=smooth(a/.294)*smooth((1.-a)/.43)
    air=field(r,d,74,6980,1)
    # Two slightly displaced folds and a lower unstable subharmonic.
    freq=curve(a,[(0.,41.),(.09,58.),(.17,114.),(.32,129.),(.44,99.),(.56,103.),(.74,73.),(.89,49.),(1.,34.)])
    freq*=1.+.023*np.sin(t*TAU*6.87)+.046*changed(t,r,18.)+.031*changed(t,r,42.)
    breath=flow(r,t,.47,29.1)
    glottis=np.zeros_like(t)
    for j,(ratio,power) in enumerate(((.497,.61),(1.,1.),(1.071,.61),(.271,.43))):
        p=np.cumsum(freq*ratio*(1.+changed(t,r,17.-3.*j)*.041),dtype='d')/SR
        z=np.mod(p,1.)
        opening=np.sin(np.minimum(1.,z/.259)*PI)*(.47+.76*aperture)
        y=opening-np.sin(np.minimum(1.,np.maximum(0.,(z-.259)/.117))*PI)*1.19
        glottis+=y*power*flow(r,t,.49,61.)*(1.+.13*changed(t,r,103.))
    glottis=np.tanh(glottis*1.38)+.373*air*breath
    # Vocal tract length changes independently of pitch. Crossfade throat, airstream, and wide-open mouth.
    z=np.zeros_like(t)
    for small,large,q,height in [(102,86,2.1,.82),(213,291,3.56,.78),(391,603,4.8,.61),(836,1140,6.7,.627),(1320,1790,7.4,.427),(1771,2210,7.9,.34),(2130,3200,9.6,.173)]:
        closed=unit(band(glottis,small,q),'rms')
        full=unit(band(glottis,large,q),'rms')
        z+=height*(closed*(1.-aperture)+full*aperture)
    z=np.tanh(.93*z)+.19*z
    z+=unit(band(air,3214,2.7),'rms')*.16*aperture**1.91*breath
    # A whistling overtone follows the first burst of air, like a length of bamboo in a gale.
    tone=curve(a,[(.0,217.),(.21,421.),(.37,593.),(.48,511.),(.59,533.),(.71,432.),(.89,231.),(1.,144.)])
    phase=tone*(1.+.027*changed(t,r,6.7)+np.sin(TAU*7.*t)*.029)
    whistle=np.sin(2.1*osc(phase)+.76*osc(phase*2.03)+.117*air)
    z+=.69*whistle*aperture**2.9*flow(r,t,.29,12.9)
    z*=smooth(a/.174)*smooth((1.-a)/.51)*flow(r,t,.23,11.74)
    x.place(b,fade(filt(z,51,8540),.033,.103),g,(.171,.087,-.13,-.41,-.36),.16,.519,.341,mode='avg',early=(.286,.187),voice=('brasscry',))
    throat(x,b-.27,g-1.93,d*1.17,pan=(.18,-.27),size=1.11,hall=.49,void=.36,hard=.439)
    # Breath scatters across the water below the jaw. The lips of the mouth are paper.
    spray(x,b+.31,g-5.92,p=(.29,-.51),d=1.37,size=2.06,kind='torch',hall=.41,void=.11)
    spray(x,b+1.51,g-9.14,p=(-.49,.34),d=1.77,size=2.1,kind='spray',hall=.39,void=.19)
