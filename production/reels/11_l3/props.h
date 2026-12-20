#pragma once
#include "scene.h"
using std::to_string;
inline v3 V(float a,float b,float c){return v3{a,b,c};}
inline v2 U(float a,float b){return v2{a,b};}
inline v4 Q(float a,float b,float c,float d){return v4{a,b,c,d};}
inline Mat at(v3 p,float a=0,float sc=1){return T(p)*Ry(a)*S(sc);}
inline float phase(float t,float s=0){return sinf(t+s);}
inline v3 circle(float a,float y,float r){return V(sinf(a)*r,y,cosf(a)*r);}
inline float flutter(float t,float k){return 1+.046f*sinf(t*13.3f+k)+.037f*sinf(t*23.f+k*.19f)+.017f*sinf(t*31.33f+k*2.6f);}
static map<string,std::unique_ptr<Batch>> caches;
template<class F> const Batch& cached(const string& key,F builder){
    auto &ptr=caches[key];if(!ptr){ptr=std::make_unique<Batch>();builder(*ptr);}return *ptr;
}
Geo bevelBox(float rad=.044f,int N=5){
    return assets.make("bevel"+to_string(rad)+"L"+to_string(N),[&](Mesh&m){
        for(v3 n:{X,-X,Y,-Y,Z,-Z}){
            v3 a=norm(cross(fabsf(n.y)>.9f?Z:Y,n)),b=cross(n,a);
            auto t=[&](int i){return i<=N?-.5f+rad*i/N:.5f-rad*(2*N+1-i)/N;};
            int nx=N*2+1;
            for(int j=0;j<=nx;j++)for(int i=0;i<=nx;i++){
                v3 p=.5f*n+t(i)*a+t(j)*b;
                v3 edge=vec(.5f-rad);v3 q=simd_clamp(p,-edge,edge);
                auto normal=norm(p-q);uint h=m.vert(q+normal*rad,normal,t(i)+.5,.5-t(j));
                if(i*j)m.quad(h-nx-2,h-nx-1,h,h-1);
            }
        }
    });
}
void wire(Batch& b,const string& id,Mat m,const vector<v3>&path,float r,Surface s,int n=36,int sides=8){
    Geo g=assets.make("w:"+id,[&](Mesh& a){tube(a,n,sides,[&](float u){return spline(path,u);},r);});
    b.put(g,m,s);
}
void glow(Show&s,v3 p,float size,unsigned color,float scale,int type=0){
    s.mote(p,size,lin(color)*scale,1,type);
}
void dustIn(Show&s,v3 center,v3 span,int count,float scale,unsigned tint,float power,int seed=281,float speed=.13f,int style=0){
    Random r(seed);
    for(int j=0;j<count;j++){
        float y=r.f(),v=r.range(.53,1.53),t=s.t*speed*v;
        float phase=r.f()*TAU;
        v3 p=V(r.f()-.5,frac(y+t/span.y)-.5,r.f()-.5)*span+center;
        p+=V(.56*sinf(.7*t+phase),.26*cosf(.31*t+phase),.32*cosf(.57*t+phase))*speed;
        float rad=scale*r.range(.32,1.28);
        float amp=power*r.range(.22,1.31)*(.72+.28*sin(phase+t*3.1));
        s.mote(p,rad,lin(tint)*amp,1,style);
    }
}
void rainIn(Show&s,int n,float wind=.24f,float amount=1,float length=1,float range=34){
    Random r(1903);
    for(int j=0;j<n;j++){
        float speed=r.range(6,11),time=s.t;
        float q=range*(j%3==0?.28f:1.f);
        v3 p={r.range(-.5,.5)*q+wind*time,r.range(-.5,.5)*q-speed*time,r.range(-.5,.5)*q+time*.08f};
        v3 ctr=s.eye+.22f*q*norm(s.target-s.eye);
        p.x-=q*floorf((p.x-ctr.x)/q+.5f);
        p.y-=q*floorf((p.y-ctr.y)/q+.5f);
        p.z-=q*floorf((p.z-ctr.z)/q+.5f);
        if(p.y<s.w.water.x||len(p-s.eye)<.63)continue;
        float a=r.range(.07,.42)*amount;
        v3 v=V(-wind,speed,-.08f);
        s.mote(p,r.range(.00045,.0028),V(.47,.74,1)*a,1,2,v*.008f*length);
    }
}
inline float swell(v3 p,float t,const World&w){
    v2 q={p.x+2.3f,p.z+15.f};t*=w.water.z;
    return (.071f*sinf(q.x*.42f+q.y*.63f-t*2.725f)+.037f*sinf(q.x*1.7f-q.y*.7f-t*4.247f)+.011f*sinf(q.x*-2.3f+q.y*3.1f-t*6.15f))*w.water.y;
}
Mat bob(v3 p,float t,const World&w,float angle=0,float sc=1){
    float h=swell(p,t,w);
    float dx=(swell(p+X*.075f,t,w)-swell(p-X*.075f,t,w))/.15f;
    float dz=(swell(p+Z*.075f,t,w)-swell(p-Z*.075f,t,w))/.15f;
    return T(p+Y*(h+w.water.x))*Rz(dx)*Rx(-dz)*Ry(angle)*S(sc);
}
void candle(Show&s,Mat m,float seed,float energy=1,int level=2,unsigned wax=0xffebb9){
    Batch&b=s.b;
    if(level>=1){
        Geo candle=lathe("candle",{{v2{.019,0}},v2{.0195,.041},v2{.0188,.046},v2{.017,.047},v2{.014,.046},v2{.008,.044},v2{0,.043}},42,true,2);
        b.put(candle,m,Surface(wax,.37,.04,.057*energy).map(Marble,.21,.23).shape(Rice));
        b.put(post,m*T(0,.048,0)*Rz(.14)*S(.0009,.011,.0009),Surface(0x251110));
        b.put(pearl,m*T(-.0006,.053,0)*S(.00097),fire(0xff390a,2));
        if(level>1)for(int i=0;i<7;i++){
            float a=rnd(i+17)*TAU,sz=rnd(i+978)*.013;
            b.put(ball,m*Ry(a)*T(0,.043-sz*.81,.0183)*S(.0014,.0034+sz,.0018),Surface(wax,.29,.07,.014).shape(Rice));
        }
    }
    float f=flutter(s.t,seed);
    Geo fireGeo=lathe("candle flame",{U(.0001,-.5),U(.48,-.37),U(.72,-.21),U(.70,-.09),U(.53,.061),U(.25,.26),U(.083,.431),U(0,.5)},22,false,2);
    b.put(level?fireGeo:pearl,m*T(0,.0625,0)*Rz(.073*sinf(s.t*9+seed))*S(.0086,.035*f,.0086),Surface(0xffd062,.48,0,11*f*energy).shape(Flame).move(3,seed));
    v3 p=point(m,Y*.0625f);float sc=len(dir(m,Y));
    glow(s,p,sc*.051f,0xff8c29,.57*energy*f);
    glow(s,p,sc*.156f,0xff470b,.105f*energy*f);
    if(level>=2)s.lamp(p,0xffa04b,.0125f*sc*sc*energy*f,.019f*sc,.76f*sc);
}
v3 petalCoord(int k,float u,float v){
    float q=u*2-1;
    float z=.014f+.115f*v+.02f*sinf(v*PI)+.005*cosf(4*v+k);
    float width=powf(max(.00003f,sinf(PI*v)),.69)*(.039f+.008f*v);
    float y=.004f+.023f*v+.066f*sq(v)+.027f*sq(q)*sinf(v*PI)-.009f*(1-fabsf(q))*sinf(v*PI);
    y+=.0015f*sinf(u*23+v*7+k)*sinf(v*PI);
    y+=.0011f*(fabsf(sinf((u-.5f)*PI*8+.05f*cosf(12*v)))-.4f)*sinf(v*PI);
    y+=.00035f*sinf(u*156+v*5+k)*sinf(v*PI);
    z-=.018f*sq(q)*sinf(v*PI);
    return V(q*width,y,z);
}
Geo petalMesh(int k,int lod){
    return assets.make("petal"+to_string(k)+"_"+to_string(lod),[&](Mesh&m){
        m.sheet(lod==2?64:6,lod==2?48:6,[&](float u,float v){
            return petalCoord(k,u,v);
        },1,1,true);
    });
}
const Batch& lotusBody(int lod,int kind){
    return cached("lotus"+to_string(lod)+":"+to_string(kind),[&](Batch&b){
        Surface base=Surface(0x89532a,.4,.11).map(Teak,.4,.5);
        if(lod==0){
            auto little=assets.make("float low",[](Mesh&m){
                m.sheet(24,2,[](float u,float v){
                    float a=u*TAU,q=.5+.5*cosf(a*8);
                    return circle(a,.011+v*(.042+.044*q),.027+v*(.058+.04*q));
                });
            });
            b.put(little,ident(),Surface(kind==1?0xffc466:0xff3b0a,.6,0,1.32f).shape(PaperArt));
            b.put(pearl,T(0,.067,0)*S(.029,.035,.029),fire(0xffb342,4.8));return;
        }
        b.put(lod>1?cylinder:post,T(0,.005,0)*S(.081,.015,.081),base);
        b.put(lod>1?cylinder:post,T(0,.0145,0)*S(.036,.006,.036),brass);
        if(lod==2){
            b.hoop(.0129f*Y,.0805,.012,gold,76,7);
            b.hoop(.002f*Y,.081,.019,brass,76,7);
        }
        Random r(170+kind);
        for(int layer=0;layer<(lod==2?3:2);layer++){
            int count=layer==2?7:layer==1?9:11;
            for(int j=0;j<count;j++){
                float a=(j+layer*.36)*TAU/count;
                Mat p=Ry(a)*T(0,.013,.01)*Rx((.215-.32*layer)+r.range(-.048,.044))*Rz(r.range(-.09,.09))*S(1.-layer*.167,1.-layer*.086,1.-layer*.081);
                unsigned col=kind==1?(layer==0?0xff8b52:0xffebbb):(layer==0?0xbf2440:layer==1?0xf74c3d:0xffb383);
                float gl=(layer==2?.18:.075)*r.range(.86,1.23);
                Surface pap=Surface(col,.66,.02,gl*(lod==1?4.2:1.)).shape(PaperArt,Q(-1,layer,0,0));
                if(lod==2)pap=pap.map(Paper,.98,1.29).scale(1.16f);
                b.put(petalMesh(j%3,lod),p,pap);
                if(lod==2){
                    auto rim=assets.make("lotus rim"+str(j%3),[&](Mesh&m){
                        for(int k:{0,1})tube(m,48,5,[&](float v){
                            return petalCoord(j%3,k,v);
                        },.00036f);
                        for(int k:{0,1})tube(m,40,4,[&](float v){
                            return petalCoord(j%3,k==0?.064:.936,.124+v*.835)+V(0,-.00016,.0001);
                        },.00010f);
                    });
                    b.put(rim,p,Surface(0xffbc68,.42,.56,.25));
                    Random dr(891+j*340+layer);
                    for(int i=0;i<12;i++){
                        float a=dr.range(.12,.87),z=dr.range(.46,.85);
                        v3 u=petalCoord(j%3,a,z);
                        v3 n=norm(cross(petalCoord(j%3,a+.001,z)-u,petalCoord(j%3,a,z+.001)-u));
                        float size=dr.range(.00021,.00099);
                        b.put(pearl,p*T(u+n*size*.19f)*faceZ(n)*S(size,size*1.15,size*.63),Surface(0xea9f6b,.135,.32,.06f).shape(Plume));
                    }
                }
            }
        }
    });
}
void lotus(Show&s,Mat m,int lod=2,int type=0,float seed=0,float energy=1){
    float f=flutter(s.t,seed);
    s.b.add(lotusBody(lod,type),m,energy*f);
    if(lod>0){
        s.b.put(roundPost,m*T(0,.036,0)*S(.022,.039,.022),brass);
        candle(s,m*T(0,.056,0),seed,energy,lod);
    }
    float size=len(dir(m,X));
    v3 p=point(m,Y*.063f);
    glow(s,p,.265*size,0xff3a06,energy*f*(lod==2?.089:.22));
    if(lod==0)glow(s,p,.092*size,0xff870c,energy*f*.81);
}
const Batch& origamiBody(int detail){
    return cached("ori_body"+to_string(detail),[&](Batch& b){
        Geo a=assets.make("kemuri"+to_string(detail),[&](Mesh&m){
            v3 rump=V(0,.04,.36),front=V(0,.13,-.28),ridge=V(0,.245,.024),chin=V(0,-.055,-.13),base=V(0,-.018,.21);
            for(int side:{-1,1}){
                v3 shoulder=V(.101*side,.08,-.048),tip=V(.009*side,.346,.653);
                v3 beak=V(.001*side,.327,-.546),nape=V(.012*side,.475,-.393);
                v3 breast=V(.049*side,.091,-.236),back=V(.047*side,.058,.223);
                m.flatTri(shoulder,front,ridge);m.flatTri(shoulder,ridge,rump);
                m.flatTri(shoulder,chin,front);m.flatTri(shoulder,base,chin);m.flatTri(shoulder,rump,base);
                m.flatTri(shoulder,back,tip);m.flatTri(back,base,tip);
                m.flatTri(shoulder,tip,rump);
                m.flatTri(shoulder,breast,chin);
                m.flatTri(breast,chin,nape);m.flatTri(front,breast,nape);
                m.flatTri(nape,beak,V(0,.321,-.357));
                m.flatTri(breast,V(0,.35,-.36),front);
                m.flatTri(back,tip,V(0,.041,.16));
            }
            m.flatTri(V(-.012,.475,-.393),V(.012,.475,-.393),front);
        });
        b.put(a,ident(),Surface(0xffebc4,.65,.009,.06).map(Paper,.71,1.18).shape(PaperArt));
    });
}
void crane(Batch&b,Mat m,float lift,float pitch=0,bool marked=true,int detail=1,float luminous=.073f){
    auto wing=assets.make("crane.wing",[](Mesh&v){
        v3 rear=V(.076,.072,.216),fore=V(.075,.077,-.21),tip=V(.758,.035,.114),fold=V(.259,.002,.016);
        v.flatTri(fore,fold,tip,U(0,0),U(.269,.538),U(1,.761));
        v.flatTri(tip,fold,rear,U(1,.761),U(.269,.538),U(0,1));
        v.flatTri(fore,rear,fold,U(0,0),U(0,1),U(.269,.538));
        v.flatTri(fore,V(.022,.033,0),rear,U(.03,0),U(.31,.46),U(0,.9));
    });
    b.add(origamiBody(detail),m,luminous/.061f);
    for(int k:{-1,1}){
        Mat a=m*S(k,1,1)*T(.076,.074,0)*Rz(lift)*Rx(pitch)*T(-.076,-.074,0);
        auto mat=Surface(0xfff1cf,.69,.011,luminous).shape(PaperArt,Q(marked&&k<0?.464:0,.487,0,.612));
        if(detail)mat=mat.map(Paper,.73,1.25);
        b.put(wing,a,mat);
    }
}
inline void craneFly(Show&s,Mat m,float t,float phase=0,bool marked=true,int lod=1,float luminous=.084){
    float a=t*TAU*1.62f+phase;
    crane(s.b,m,.19f+.69f*sinf(a)+.093f*sinf(a*2+.4),.065f*cosf(a),marked,lod,luminous);
}
// Offline refined geometry, common packed layout with Vtx.
Geo sculpt(string name){
    return assets.make("disk:"+name,[&](Mesh&m){
        std::ifstream f("assets/geo/"+name+".bin",std::ios::binary);
        uint a=0,b=0;f.read((char*)&a,4);f.read((char*)&b,4);
        ensure(a>0&&b>0&&a<20000000&&b<100000000,"Geometry "+name);
        m.v.resize(a);m.idx.resize(b);
        f.read((char*)m.v.data(),a*sizeof(Vtx));f.read((char*)m.idx.data(),b*4);
        ensure(bool(f),"Truncated geometry "+name);
    });
}
