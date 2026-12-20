"""Original underglaze cobalt decoration and a traditional tear-off almanac.
This script draws all decoration from strokes, simple ink blooms and type."""
from fibres import *
from math import pi,sin,cos
from scipy.ndimage import map_coordinates
twopi=2*pi
def china():
    w=3072
    # Glaze on a hand-thrown bowl. u around, v up from the foot to the lip, then inside.
    fog=Image.new('L',(w,w),0)
    d=ImageDraw.Draw(fog)
    def pt(c):return (round(c.real),round(c.imag))
    def stroke(x0,x1,r,k):
        d.line([pt(x0),pt(x1)],fill=k,width=int(r+1))
    def curve(p0,p1,p2,p3,width,k):
        p=p0
        for t in np.arange(1/47,1.00001,1/47):
            q=p0*(1-t)**3+p1*(3*(1-t)**2*t)+p2*(3*t*t*(1-t))+p3*t**3
            r=width*(.18+.82*sin(t*pi)**.49)
            stroke(p,q,r,int(k*(.83+.15*cos(t*pi))))
            p=q
    def leaf(x,direc,l,w):
        e=l*complex(cos(direc),sin(direc))
        pts=[]
        for a in (-1,1):
            for t in np.linspace(0,1,21)[::a]:
                y=x+e*t+1j*e*(w/l*float(sin(pi*t))**.93*(a+.58))
                pts.append(pt(y))
        d.polygon(pts,fill=int(rng.integers(159,243)))
        curve(x,x+e*(.35+.11j),x+e*.81,x+.941*e,1.73,63)
    def plum(x,angle,L):
        for a in np.arange(5)*twopi/5+angle:
            e=L*complex(cos(a),sin(a))
            curve(x,x+e*(.92-1.01j),x+e*(1.19+.42j),x+e*.64j,6,191)
            curve(x,x+e*(.83-.73j),x+e*(.874+.29j),x+e*.41j,8,98)
        for a in np.arange(13)*twopi/13+angle:
            e=L*complex(cos(a),sin(a))*rng.uniform(.21,.46)
            stroke(x,x+e,1,212)
            q=x+e
            d.ellipse((q.real-3,q.imag-3,q.real+3,q.imag+3),fill=233)
    # paint in a ratio compatible with a 410mm circumference by 174mm developed profile
    for i in range(8):
        x=complex((i+.5)*w/8,.78*w)
        curve(x-197+86j,x-37+18j,x+93-9j,x+157-149j,10,203)
        curve(x-177+73j,x-117-14j,x-63-114j,x-173-169j,5,211)
        for j in range(7):
            a=(j+.5)/7
            c=x-122+247*a+1j*(63-149*a)
            leaf(c,-1.541+.413*a,65+27*sin(j),13)
            leaf(c,.704,49+12*cos(j),9)
        plum(x-144-112j,.43*i,47)
        plum(x+126-119j,.37*i,39)
        plum(x+87+42j,.64*i,51)
        for j in range(3):
            leaf(x+53+49j,-3.438-.32*j,56+j*4,10)
    for y,r,k in [(0.125,9,199),(.367,4,162),(.42,8,187),(.466,14,211),(.544,7,233),(.563,4,172),(.624,17,224),(.643,5,217),(.878,6,158),(.893,9,203),(.936,8,234)]:
        d.line((0,y*w,w,y*w),width=int(r),fill=k)
    for j in range(48):
        for y,sign in [(.592,1),(.337,-1)]:
            a=j*w/48+1j*w*y
            b=w/48
            curve(a,a+b*(.57-.79j*sign),a+b*(.41+.83j*sign),a+b,6,212)
            leaf(a+b*.3,-.991*sign,24,4)
    for j in range(35):
        x=(j+.5)*w/35
        plum(complex(x,.184*w),j,29)
    ink=np.array(fog.resize((2048,2048)),dtype=np.float32)
    y,x=np.mgrid[:2048,:2048].astype('f4')
    def noise(N):
        return np.asarray(Image.fromarray(rng.normal(size=(N,N)).astype('f4')).resize((2048,2048),3))
    ink=map_coordinates(ink,[y+noise(93)*.946,x+.47*noise(256)],mode='wrap',order=1)
    ink=.78*gaussian_filter(ink,.64)+.29*gaussian_filter(ink,2.6)+.16*gaussian_filter(ink,6.)
    ink=np.clip(ink*(1+.14*noise(72)+.11*noise(244)+.079*noise(1256))/207,0,1)[...,None]
    body=3.6*noise(34)+1.6*noise(409)+2.76*noise(2026)+1.8*np.sin(.671*y)
    body=body[...,None]+np.array([232,236,221],dtype=np.float32)
    ar=body*(1-ink)**1.97+np.array([18,42,89],dtype=np.float32)*(1-(1-ink)**1.97)
    write(Image.fromarray(np.uint8(ar.clip(0,255))),'cobalt')
def almanac():
    a=Image.new('RGB',(2048,2048),(242,233,201));d=ImageDraw.Draw(a)
    c=(168,36,21)
    ink=(51,43,35)
    d.rectangle((0,0,2048,312),fill=c)
    for j,t in enumerate('江城日曆'):
        d.text((548+j*314,158),t,font=font('Libian',231),anchor='mm',fill=(246,223,152))
    for r in [52,69]:
        d.rectangle([r,340+r/3,2048-r,2048-r],width=5,outline=c)
    d.text((1024,527),'農 曆 七 月',font=font('Hannotate',167,1),fill=ink,anchor='mm')
    d.text((1024,1051),'十五',font=font('Xingkai',778),fill=c,anchor='mm')
    d.line((160,1474,1880,1474),fill=ink,width=5)
    d.text((1024,1647),'中 元 節',font=font('Libian',218),fill=ink,anchor='mm')
    d.text((1024,1850),'祭 祖   •   放 河 燈',font=font('Hannotate',94,1),fill=c,anchor='mm')
    write(a,'calendar')

def blueprint():
    # Fine two-colour resist print on indigo cotton. Repeat within the tile.
    dim=2048
    a=Image.new("RGB",(dim,dim),(39,49,69))
    d=ImageDraw.Draw(a,"RGBA")
    R=np.random.default_rng(1219)
    for i in range(146):
        p=R.uniform(0,dim,2)
        angle=R.random()*twopi
        shade=R.uniform(.59,1.)
        def rgb(c,alpha=255):return (*np.uint8(np.array(c)*shade),alpha)
        for u in (-dim,0,dim):
            for v in (-dim,0,dim):
                origin=p+[u,v]
                if max(abs(origin-1024))>1191:continue
                def at(t,y=0):return origin+np.array([cos(angle)*t-sin(angle)*y,sin(angle)*t+cos(angle)*y])
                twig=rgb((153,157,149))
                d.line([tuple(at(k,11*sin(k*.033))) for k in range(-57,63)],fill=twig,width=3)
                for h in range(5):
                    k=h*24-57;m=1 if h%2 else -1
                    pt=[at(k+31*t+m*2,11*sin(k*.033)+27*t*m+sign*10*sin(pi*t)) for sign in [1,-1] for t in np.linspace(0,1,11)[::sign]]
                    d.polygon(list(map(tuple,pt)),fill=rgb((117,153,163)))
                    d.line([tuple(at(k,11*sin(k*.033))),tuple(at(k+30,11*sin(k*.033)+25*m))],fill=rgb((205,196,166)),width=2)
                for pos,scale in [(at(56,8),1.),(at(22,-37),.71),(at(-11,37),.68)]:
                    for j in range(6):
                        theta=j*twopi/6+angle
                        x,y=pos+17*scale*np.array([cos(theta),sin(theta)])
                        L=11.5*scale
                        d.ellipse((x-L,y-L,x+L,y+L),fill=rgb((223,199,155)),outline=rgb((73,74,89)),width=2)
                        d.line([tuple(pos),(x,y)],fill=rgb((121,98,69)),width=2)
                    x,y=pos
                    d.ellipse((x-6,y-6,x+6,y+6),fill=rgb((182,123,80)))
    y,x=np.mgrid[0:dim,0:dim].astype("f4")
    q=R.normal(size=(dim,dim)).astype('f4')*4.6+np.sin(y*1.517+x*.07)*4.1+np.sin(x*1.757-y*.103)*3.
    out=np.asarray(a).astype('f4')+q[...,None]
    write(Image.fromarray(np.uint8(out.clip(0,255))),'indigo')
if __name__=='__main__': china();almanac();blueprint()
