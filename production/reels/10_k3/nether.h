#pragma once
#include "director.h"
namespace du {
// A line of sight from the river runs from +Z past the bridge (Z=0), on to
// the altar on X=0,Z=-482. Mountains are built from overlapping splintered pillars.
const Surface coal=Surface(0x63747f,.328,.23,.021).map(Crag,.846,1.49,2,3);
const Surface lichen=Surface(0x616b5e,.458,.045,.018).map(Moss,.776,.768);
const Surface redPine=Surface(0x974128,.58,.07,.027).map(Moss,.64,1.19);
const Surface wood=Surface(0x472a24,.463,.128,.033).map(Teak,.631,.76,1,3);
const Surface roofSlate=Surface(0x577383,.281,.344,.027).map(RoofTile,.751,.847,2,1);
const Surface steepWall=Surface(0x8c8c87,.433,.169,.017).map(Masonry,.916,1.238,4,4);
const Surface goldTrim=Surface(0xef9c41,.385,.663,.354).map(BronzeOx,.409,.473);
const Surface windowGlass=Surface(0x421f17,.347,.149,2.16).shape(FrameWindow,Q(.325,.351,.891,0));
const Surface current=Surface(0x7bcad5,.351,.149,.326).shape(Liquid,Q(.416,0,0,0));
Geo leanRoof(int k,int lod){
    return assets.make("smallroof"+str(k)+str(lod),[&](Mesh&m){
        float l=k==1?1:k==2?1.78:2.08;
        float height=k==1?.976:k==2?.666:.82;
        for(int j=0;j<4;j++){
            m.sheet(lod?14:6,lod?6:3,[&](float u,float v){
                float a=u*2-1;
                float z=1-v,x=l-v*(k==1?.999f:.72f);
                float h=height*v*(.366+.634*v)+.437*powf(fabsf(a),5.63f)*cu(1-v);
                float sign=j>1?-1:1;
                return (j&1?V(x*sign,h,-z*a*sign):V(x*a*sign,h,z*sign));
            },k==1?1:2,1);
        }
    });
}
Geo leanFret(int k,int lod){
    return assets.make("smallfret"+str(k)+str(lod),[&](Mesh&m){
        float l=k==1?1:k==2?1.78:2.08;
        float height=k==1?.976:k==2?.666:.82;
        for(int j=0;j<4;j++)m.sheet(lod?14:6,1,[&](float u,float v){
            float a=u*2-1;
            float h=.437*powf(fabsf(a),5.63f)-.087f*(1-v);
            float sign=j>1?-1:1;
            return (j&1?V(l*sign,h,-a*sign):V(l*a*sign,h,sign));
        });
        if(k!=1)m.append(*cube,T(0,height+.046,0)*S((l-.58)*2,.099,.084));
        else m.append(*pin,T(0,height+.21,0)*S(.049,.687,.049));
    });
}
const Batch& shop(int type,int lod=0){
    // Scores of small tiled shop houses form the waterline. No billboards in the streets.
    return cached("shop"+str(type)+str(lod),[&](Batch&b){
        int k=type%3;
        int n=1+type/3;
        float l=k==1?1:k==2?1.78:2.08;
        float height=k==1?.976:k==2?.666:.82;
        float h=n*.834;
        b.box(V(0,h*.486,0),V((l-.24f)*2,h,.757f*2),type%2?umber:wall);
        for(int side=0;side<4;side++){
            float r=side%2?.757f:l-.24f,d=side%2?l-.24f:.757f;
            Mat m=Ry(side*PI*.5)*T(0,0,d+.008);
            b.put(plane,m*T(0,h*.493,0)*S(r*1.93,h*.893,1),windowGlass.texUV(Q(int(5*r),n,0,0)).seedAt(type*7+side*8));
            if(lod&&side<3){
                int count=int(r*3.36+.51);
                for(int j=0;j<=count;j++){
                    float x=r*(2.f*j/count-1);
                    b.box(m,V(x,h*.56,.044),V(.072,h*.99,.073),lacquer);
                    if(j<count&&side==0&&(type+j)%2){
                        b.put(pin,m*T(x+.18,h-.29,.18)*S(.081,.219,.081),wick.emit(3.792));
                    }
                }
            }
        }
        b.put(leanRoof(k,lod),T(0,h,0),roofSlate);
        b.put(leanFret(k,lod),T(0,h,0),goldTrim);
        b.box(V(0,h-.073,0),V(l*2-.124,.124,1.87),lacquer);
        if(n>1){
            for(int i=1;i<n;i++){
                if(lod){
                    Mat m=T(0,i*.834-.062,0)*S(.996,.827,.965);
                    b.put(leanRoof(k,0),m,roofSlate);
                    b.put(leanFret(k,0),m,goldTrim.emit(.237));
                }
                b.box(V(0,i*.834-.063,0),V(l*2-.208,.104,1.71),type%2==1?gilt.emit(.249):lacquer);
            }
        }
        if(lod>0){
            b.box(V(0,-.075,0),V(l*2-.21,.159,1.84),wood);
            for(int i:{-1,1})for(int j:{-1,1}){
                b.put(pin,T((l-.241)*i,-.641,.76*j)*S(.079,1.42,.079),wood);
                if(type%4==2)b.put(pin,T((l-.03)*i,h+.043,.991*j)*S(.071,.293,.071),wick);
            }
        }
    });
}
const Batch& pine(int k,int lod,bool red=false){
    return cached("pine"+str(k)+":"+str(lod)+str(red),[&](Batch&b){
        Random r(442+k*79);
        Surface bark=timber.hue(V(.78,.74,.76));
        float side=r.range(-.81,.36);
        vector<v3> p{V(.07,-.17,0),V(-.03,.27,0),V(.08+side*.27,.58,.1),V(side*.48,.781,.033),V(side*.57,.993,.17)};
        auto trunk=assets.make("pineTrunk"+str(k)+":"+str(lod),[&](Mesh&m){
            sweep(m,lod?17:6,lod?8:4,[&](float t){return spline(p,t);},[](float t){return .046*(1.-.94*t)+.007;});
        });
        b.put(trunk,ident(),bark);
        auto cloud=assets.make("cloud"+str(lod),[&](Mesh&m){
            m.sheet(lod?23:8,lod?11:4,[&](float u,float v){
                float a=TAU*u,c=sin(v*PI);
                float x=sinf(a)*c,z=cosf(a)*c;
                float f=fbm(3*x+7.91,3*z+4.21),q=.62+.658*f;
                float y=powf(v,.62)*.29-.19+.16*f+.021*cosf(21*a);
                return V(x*q,y,z*q);
            });
            if(lod){
                Random r(982);
                for(int j=0;j<194;j++){
                    v3 p=r.ball()*V(.83,.23,.83);
                    float w=r.range(.03,.143);
                    v3 x=r.ball()*w,z=r.ball()*w;
                    m.flatTri(p-x,p+z,p+x+Y*.093f);
                }
            }
        });
        int layers=lod?19:7;
        for(int j=0;j<layers;j++){
            float t=.387+.612*j/layers,a=j*2.371+k*.1;
            v3 origin=spline(p,t),dir=circle(a,r.range(.076,.186),r.range(.113,.521)*(1.34-t)),spot=origin+dir;
            float w=r.range(.139,.362);
            b.beam(origin,spot,.024,.018,bark);
            b.put(cloud,T(spot)*Ry(a)*Rz(r.range(-.227,.24))*S(w,w,w*.848), (red?redPine:lichen).shape(Foliage).scale(r.range(.713,1.37)));
        }
    });
}
const Batch& cascade(int lod){
    return cached("falls"+str(lod),[&](Batch&b){
        // Unit width at the lip, unit drop. Individual streamlets break up in flight.
        auto water=assets.make("big falls"+str(lod),[&](Mesh&m){
            int n=lod?22:7;Random r(293);
            for(int j=0;j<n;j++){
                float x=r.range(-.419,.419),w=r.range(.014,.198),q=r.range(.036,.56);
                float z=r.range(-.14,.131),h=r.range(.681,1.141);
                m.sheet(lod?4:2,lod?16:8,[&](float a,float v){
                    float t=1-v;
                    float y=-sq(t)*h;
                    float b=.043*sin(15*x+6.31*t)+.034*sin(1.71*z+16.34*t)*t;
                    return V(x+w*(a-.5)*(1+t)+b*t,y,z+q*t+.049*cosf(x*8+a*PI)*t);
                });
            }
        });
        b.put(water,ident(),current);
    });
}
void waterfalls(Show&s,v3 a,float width,float height,int lod,float strength=1){
    s.b.add(cascade(lod),T(a)*S(width,height,width),.684*strength);
    Random r(416);
    for(int i=0;i<(lod?417:103);i++){
        float v=r.range(.63,1.247);
        float q=frac(r.f()+s.t*v*sqrtf(5.f/height));
        v3 p=a+V(r.range(-.66,.66)*width,-q*q*height,(q*.582+r.range(-.114,.236))*width);
        s.mote(p,width*r.range(.002,.019),V(.52,.867,.951)*strength,.594,3,V(.013,-.032*height*q,.007));
    }
    for(int i=0;i<(lod?36:14);i++){
        v3 q=a+V(width*r.range(-.91,.91),height*r.range(-1.05,-.69),width*r.range(.16,.84));
        s.mote(q,r.range(.267,1.61)*width,V(.144,.286,.368),.241,5);
    }
}
void lightBridge(Batch&b,v3 a,v3 c,float depth,int n,float scale,int lod=0,int seed=28,bool white=false){
    Random r(seed);
    auto at=[&](float u){return mix(a,c,u)-Y*(depth*4.f*u*(1-u));};
    for(int j=0;j<n;j++){
        float u=float(j)/n,v=float(j+1)/n;
        b.rod(at(u),at(v),scale*.024,lead,pin);
        if(j==0)continue;
        Mat m=T(at(u))*Rz(.069f*sin(j*3.16f))*S(scale);
        if(lod>=1)b.add(lampSet(lod-1,white),m*T(0,-.896,0),r.range(1,1.62));
        else b.put(pin,m*T(0,-.6,0)*S(.479,.876,.479),(white?pallid:wick).emit(r.range(1.733,4.334)));
    }
}
void flyingPath(Batch&b,v3 a,v3 d,float s,int lod=0,int style=0){
    v3 x=norm(d-a),z=norm(cross(x,Y)),u=cross(z,x);float w=len(d-a);
    Mat m=basis(x,u,z,(d+a)*.5f)*S(s);float length=w/s;
    b.box(m,V(0,-.406,0),V(length,.819,4.31),style?wood:bluestone.texUV(Q(length*.24,.873,0,0)));
    for(int k:{-1,1}){
        b.box(m,V(0,-.466,k*2.153),V(length,.316,.147),scroll(.128*length,.073,.142));
        if(lod)rails(b,m*T(0,.046,k*2.071),length,lod);
        else b.box(m,V(0,.481,k*2.071),V(length,.739,.212),lacquer);
        if(style==1){
            chain(b,m,V(-length*.49,2.641,k*2.16),V(length*.49,2.39,k*2.16),3.69,.249,0,1.13,patina);
        }
    }
    int n=1+int(length/6.41);
    for(int i=0;i<n;i++){
        float q=(i+.5f)/n-.5f;
        for(int k:{-1,1}){
            if(i%2==1&&lod==0)continue;
            Mat p=m*T(q*length,0,k*2.069);
            b.put(pin,p*T(0,1.481,0)*S(.081,3.178,.081),umber);
            b.put(pin,p*T(0,3.09,0)*S(.249,.713,.249),style==2?pallid:wick.emit(3.164));
            if(lod==1)b.box(p,V(0,3.61,0),V(.62,.139,.62),oxide);
        }
    }
    if(style==2){
        int n=max(1,int(length/11.f));
        for(int i=0;i<n;i++)b.add(hall(lod?1:0,3),m*T(((i+.5f)/n-.5)*length,0,0)*S((length/n)/21.95,.833,.813),.74);
    }
}
void hillGroup(Batch&b,Mat m,int seed,int count,int lod){
    // Houses wrap around the contours. Only the inward-facing arc has shop fronts.
    Random r(seed);
    for(int j=0;j<count;j++){
        float y=r.range(.012f,.19f),z=j*13.976f;
        float x=3.373*sin(z*.028+seed*.171)+1.779*sin(z*.149);
        float th=r.range(-.157f,.183f);
        float base=r.range(1.18,4.711)+y*x;
        int floors=r.rint(3),type=r.rint(3);
        float sc=type==1?r.range(3.5,5.73):r.range(2.711,3.211);
        Mat a=m*T(z,base,x)*Ry(th);
        b.box(a,V(0,-base*.583-1.93,-1.13),V(14.217,base*1.174+4.12,14.6),steepWall.texUV(Q(2.33,2.1,0,0)));
        b.box(a,V(0,0,-.41),V(14.69,.539,14.153),bluestone);
        b.add(shop(type+floors*3,lod),a*T(0,.304,1.011)*S(sc),r.range(.31,1.73));
        if(j%4==1)b.add(pine(j%5,0,j%3),a*T(-6.32,-.344,5.53)*S(7.46));
        if(lod){
            rails(b,a*T(0,.176,6.639),14.24,1,true);
            b.add(stoneLantern(0),a*T(6.606,.38,6.25)*S(1.512));
        }
    }
}
}
