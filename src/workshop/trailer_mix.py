"""Foley conform from pre-master stems plus new transitions for the one minute theatrical cut."""
from river_score import *
from firevoice import *
from sound_i import flock
from teaser import edit
def sound_at_cut():
    track=np.zeros((60*SR,2),'f')
    # A little pre-lap on motion and a longer end on a reverb. All cuts use unretimed originals.
    gains=dict(A01=1.8,A04=1.67,A02=3.8,A05=.69,C01=1.7,
        B03=1.3,C02=1.48,C09=-.9,D03=.56,D04=.73,D07=1.27,D05=.83,D08=-2.87,D09=.24,D11=-.94,E01=.19,E06=.9,
        F09=-.31,F13=.63,G02=2.07,G03=1.71,G06=1.61,G07=.65,H03=1.31,H05=.51,H06=.34,
        H07=1.8,H08=.13,I02=-.91,I06=-.23,I07=.46,J01=-.14,I11=-1.5,J06=-1.37,J08=-.47,
        J12=.09,J13=1.71,J14=.67,J15=-.26,K03=1.21,K06=.04,K08=.87,L07=1.21)
    for shot in edit():
        key=shot['shot']
        sec=shot['length']/24.
        a=min(.143,sec*.21)
        r=min(.26,sec*.294)
        if key in ('J06','J13','E01','K08','K03','I07'):r=.419
        if key in ('G02','A05','K06','L07'):a=.29
        if key in ('I06','D08','F13','J15','K06','C09'):r=.094
        # About half of the fade sits outside the edit.
        front=round(a*.618*SR)
        length=2000*shot['length']+front+round(r*.623*SR)
        src=count(HANDLE)+(shot['src']%960)*2000-front
        for sub,adjust in [('direct',0.),('space',-.23)]:
            p=CACHE/f'sound_{key[0]}.{sub}.wav'
            y,rate=sf.read(p,start=src,frames=length,dtype='float32')
            assert rate==SR and y.shape==(length,2)
            fade(y,a,r)
            paste(track,y*db(gains[key]+adjust),2000*shot['frame']-front)
    return track

def design(x):
    drop(x,.31,-35.4,p=.19,size=.76,kind='glass')
    rustle(x,3.89,-34.71,d=.74,p=(.19,-.21),kind='fold',size=1.29,dt=-.08)
    grain(x,8.04,-33.17,p=.16,hero=False)
    x.note(8.33,'cup','D5',2.71,-36.13,v=.34,pan=.24,hall=.169)
    passby(x,12.79,-34.21,.87,(.33,-.28),.72,style='light')
    drop(x,13.07,-32.84,p=.31,size=.84,kind='water',hall=.31)
    weather(x,12.836,3.1,-33.21,'wind',shape=[.31,.86,1.,.36])
    passby(x,16.,-26.46,.87,(-.39,.51),1.16,style='wide')
    passby(x,19.98,-25.63,.761,(.71,-.57),.94,style='edge')
    spray(x,20.1,-28.49,d=.57,size=1.13)
    thunder(x,23.96,-23.73,p=-.32,dt=.047,d=2.03,near=.83)
    metal(x,26.01,-28.17,p=-.31,size=1.23,d=.63)
    passby(x,26.93,-27.5,.379,(.36,-.63),.93,style='edge',hall=.34)
    passby(x,28.04,-26.31,.513,(-.16,.61),1.4,style='mud',hall=.39)
    crush(x,30.,-25.1,f0=51,d=1.31,p=-.16)
    wing(x,31.04,-25.2,pan=.14,size=1.31)
    passby(x,31.89,-24.93,1.58,(.44,-.39),1.42,style='wide',hall=.46)
    thunder(x,32.04,-26.53,p=.37,dt=.17,d=3.1,near=.63,hall=.51)
    passby(x,35.993,-29.94,.94,(.41,-.53),.78,style='cloth')
    x.note(36.,'wind','G5',3.16,-34.36,v=.46,pan=.34,hall=.54,void=.31)
    jewels(x,38.1,-33.76,d=.53,pan=(-.21,.31))
    rift(x,39.04,-26.6,d=.67,size=1.14,pan=(-.61,.11))
    drop(x,40.16,-32.6,p=-.21,kind='water',size=1.16,hall=.61,void=.49)
    weather(x,39.929,5.04,-37.3,'room',shape=[.37,.97,.81,.37])
    tick(x,44.7,-37.21,2,p=.23)
    sheen(x,46.24,-34.48,d=1.64,pan=(-.39,.26),size=.72)
    x.note(48.,'cup','D5',3.49,-32.3,v=.391,pan=.21,hall=.43,void=.22)
    soil(x,48.26,-30.21,d=1.17,pan=(-.31,.42),speed=.79,hall=.46)
    passby(x,49.911,-27.69,1.12,(-.43,.36),1.29,style='wide',hall=.36)
    jewels(x,52.23,-34.16,d=1.31,pan=(-.39,.31))
    sheen(x,54.12,-36.17,d=1.21,pan=(-.23,.19),size=1.13)
    rustle(x,56.17,-31.49,d=1.49,p=(.17,-.43),kind='sleeve',size=1.86,hall=.46,void=.34)
    passby(x,56.,-25.9,1.77,(.41,-.51),1.96,style='wide',hall=.44,void=.31)
    wing(x,60.86,-29.4,pan=-.24,size=.79)
    wing(x,61.54,-27.08,pan=.26,size=1.17)
    flock(x,62.7,1.41,-32.94,11)
    thunder(x,64.,-23.17,p=-.213,near=.79,d=3.31,hall=.32,void=.33)
    passby(x,67.94,-24.67,.87,(-.63,.48),1.63,style='wide')
    metal(x,69.,-28.93,p=.39,d=.686,size=1.71)
    passby(x,69.96,-25.17,.61,(-.57,.51),1.27,style='mud')
    x.perc(70.,'fx3_short_r03_main',-34.7,.317,.73,dur=1.71,lp=6930,hall=.49,void=.29)
    sparks(x,71.07,-30.63,p=.23,d=.69,s=.74)
    rift(x,72.01,-26.89,d=1.67,size=1.4)
    passby(x,73.52,-24.44,1.04,(.51,-.46),1.63,style='wide')
    passby(x,75.847,-23.33,1.31,(.34,-.71),1.64,style='wide',hall=.36)
    thunder(x,76.08,-26.08,p=.39,d=2.37,near=.71,dt=.07,hall=.46)
    passby(x,79.71,-23.87,1.26,(-.46,.51),1.86,style='wide')
    crush(x,79.99,-23.61,f0=46,d=2.27,p=-.13,hall=.41)
    x.note(80.17,'wind','A4',5.,-32.1,v=.76,pan=-.21,hall=.61,void=.32)
    spray(x,80.071,-26.21,d=2.08,p=(-.41,.34),size=1.46,kind='torch',hall=.54)
    passby(x,85.49,-26.77,.816,(.51,-.61),1.14,style='edge')
    wing(x,86.41,-29.13,pan=.17,size=1.13)
    sheen(x,86.994,-35.53,d=1.06,pan=(.61,-.39),size=.94,hall=.53,void=.34)
    x.note(87.613,'stone','D6',2.17,-32.54,v=.41,pan=.31,hall=.56,void=.41)
    passby(x,88.,-29.,1.43,(-.41,.36),1.43,style='light')
    drop(x,93.613,-32.57,p=.19,size=1.23,kind='water',hall=.57,void=.42)

def mix():
    x=stage('sound')
    design(x)
    y=picture(x)
    z=sound_at_cut()
    fx=z+y
    sf.write(TEMP/'teaser_fx.float.wav',fx,SR,'FLOAT')
    print('FX',logamp(np.sqrt((fx.reshape(12,-1)**2).mean(axis=1))).round(1),flush=True)
    score,sr=sf.read(TEMP/'score_60.float.wav',dtype='float32')
    assert sr==SR
    score[:,0]*=db(.17);score[:,1]*=db(-.17)
    mm.D=60
    mm.lines(score,[(0.,.16),(5.,.0),(10.,-.21),(11.39,-.81),(12.4,.0),(15.,.14),(20.,.04),(24.91,.0),(25.,.27),(30.,.0),(39.73,-.21),(45.,.0),(45.81,-.61),(46.35,-1.44),(47.,-.31),(48.,.0),(50.,-.27),(53.74,-.31),(54.26,-1.16),(54.96,.13),(60.,.0)])
    printmaster(score+fx,'trailer',-15.33)
if __name__=='__main__':mix()
