#pragma once
#include "rhizome.h"
namespace earth {
// Rice tillers and wet panicles. A distant stalk is a swept rachis with a fan
// of hulls. A close one keeps the individual caryopses, stems, spikelets and awns.
inline v3 petiole(float u,float v,float strain){
    float bend=mix(1.44f,3.151f,strain);
    float width=(.417+.611*sinf(PI*powf(v,.719)))*(1.-powf(v,6.f));
    float x=(u-.5)*width;
    return V(x*.039+.045*sq(v)*sinf(v*4+strain*9.31),
        sinf(v*bend)/bend+.041*v,
        -(1.-cosf(v*bend))/bend+.008*abs(x*2)-.003*sq(x*2));
}
inline Geo shoot(int seed,int lod){
    return assets.make("rice leaf"+str(seed)+str(lod),[&](Mesh&g){
        g.sheet(lod==2?11:lod?4:2,lod==2?49:lod?16:6,[&](float u,float v){
            return petiole(u,v,rnd(8831+seed*13));
        });
    });
}
inline v3 stemAxis(float u){return V(.039*sinf(u*4.3),u,.067*sq(u)-.018*sin(4*u));}
inline Mat flourish(float growth,float sway,float length,float wind){
    return Rz(sway-.063)*Rx(.086+.043*wind)*S(.376+.624*growth,length*(.033+.967*growth),.376+.624*growth);
}
inline Mat tip(Mat x,float strain,float ang,float scale){
    return T(point(x,stemAxis(1)))*Ry(ang+1.217)*Rx(.141-.261*strain)*Rz(-.149+.413*strain)*S(scale);
}
inline v3 keyGrain(float g,float h,float t){
    return point(tip(flourish(g,.026*sin(t*2.36),1.174,.041),h,3.47,.341*h),node(.616,.711));
}
inline void mature(Batch&b,Mat m,float g,float h,float size,float sway,float wind,int seed,int lod){
    auto s=flourish(g,sway,size,wind);
    auto reed=assets.make("reed stalk"+str(lod),[&](Mesh&mesh){
        sweep(mesh,lod==2?84:19,lod==2?18:6,stemAxis,[](float u){return .005-.0027*u+.00146*powf(max(0.f,sinf(u*6.4f*PI)),13.f);});
    });
    auto material=Surface(mix(lin(0x91b339),lin(0xe7a735),.86f*h),.479,.016,.021).map(Paper,.311,.644,1,9).shape(Foliage);
    b.put(reed,m*s,material);
    Random r(seed+5741);
    for(int j=0;j<8;j++){
        float u=.089+j*.111;
        float span=r.range(.341,.633);
        float phi=j*2.961+r.range(-.61,.61);
        auto p=point(s,stemAxis(u));
        float v=ss(g,u-.137,u+.173);
        if(v<.016)continue;
        Mat k=T(p)*Ry(phi)*Rx(.451-.634*v)*Rz(.116*wind+.073*cos(wind*1.41+j));
        b.put(shoot((seed+j)%7,lod),m*k*S(span*v)*S(.711+.19*v,1,.191+.809*v),material.scale(r.range(.611,1.157)));
        if(lod)b.put(lod==2?ball:pearl,m*k*S(.0041,.0241,.0041),green);
    }
    if(h>.004)b.add(ear(seed%5,lod,false),m*tip(s,h,3.47+seed*.73,.341*h),.261+.73*h);
}
}
namespace earth {
inline float landscape(float x,float z){
    float cliff=ss(fabsf(x),4,18)+ss(-z,7,29);
    float fall=ss(-z,17,35)*48+ss(fabsf(x),16,34)*33+ss(-z,29,169)*154;
    return .39*sinf(.17*x+.11*z)+.221*sinf(.123*z-.34*x)+.053*sinf(.47*z+.91*x)
          -fall+cliff*(.417+1.36*(fbm(.057*x,.057*z,4,417)-.35));
}
inline Geo tillers(int sector,int lod,int subset){
    return assets.make("panicles"+str(sector)+str(lod)+str(subset),[&](Mesh&g){
        Random r(23751+sector*19);
        int count=lod==2?96:lod==1?76:51;
        for(int i=0;i<count;i++){
            float y=r.range(.836,1.12);
            float w=r.range(.63,1.126),a=r.f()*TAU;
            float x=(i%9+r.f())/9-.5,z=(i/9+r.f())/10-.5;
            if(i>=90)z-=1;
            v3 begin=V(x,0,z);
            auto m=T(begin)*Ry(a);
            float arc=r.range(-.19,.19);
            float walk=r.range(-.19,.21);
            float tone=r.range(.479,.963);
            float thickness=r.range(.0027,.0059);
            float rnd=r.range(.11,.77);
            auto stalk=[&](float q){
                return V(q*arc+.041*sinf(q*4.117),y*q,walk*sq(q));
            };
            if(!subset){
                int nf=lod==2?5:lod?4:3;
                g.sheet(lod==2?4:2,lod==2?9:3,[&](float u,float v){
                    float a=TAU*u;
                    return point(m,stalk(v)+circle(a,0,thickness*(1.317-.574*v)));
                });
                for(int j=0;j<nf;j++){
                    float az=2.493*j+tone*.813;
                    float v=.279+.661*j/nf;
                    float span=.413+.261*sinf(j*.77+tone);
                    float bend=j==nf-1?1.131:2.513-rnd*.237;
                    auto origin=point(m,stalk(v));
                    auto yaw=Ry(az+a);
                    g.sheet(lod==2?2:1,lod==2?6:lod?4:2,[&](float u,float t){
                        float angle=t*bend;
                        v3 p=V((u-.5)*.044*w*(1.-powf(t,3.6f)),span*sinf(angle)/bend,span*(1.-cosf(angle))/bend);
                        p.x+=t*t*.041*cosf(t*4.7+j);
                        return origin+dir(yaw,p);
                    });
                }
            }else{
                auto p=stalk(1);
                float length=.221*w;
                auto corn=[&](float v){
                    float q=v*(2.31+.86*rnd);
                    return point(m,p+V(-.026*v,.67*length*sinf(q),length*(1.-cosf(q))*.63));
                };
                int sides=lod==2?5:lod==1?3:2;
                int parts=lod==2?9:lod==1?5:3;
                auto crown=[&](float v){return .0141*w*powf(max(.013f,sinf(v*PI)),.498f);};
                sweep(g,parts,sides,corn,crown);
                if(lod==2){
                    for(int k=0;k<16;k++){
                        float t=(k+.5)/17;
                        auto o=corn(t);
                        v3 b=dir(m,X*(k%2?1.f:-1.f)+Z*.431f);
                        v3 d=norm(corn(t+.01)-o);
                        g.flatTri(o-.021*d,o+.026*d+.034*b,o+.023*d,U(.1,0),U(.537,.51),U(1,1));
                    }
                }
            }
        }
    });
}
}
namespace earth {
inline bool coneContains(Show&s,v3 p,float rad){
    auto v=p-s.eye;
    auto w=norm(s.target-s.eye);float d=dot(v,w),r=tan(s.fov*DEG*.5);
    if(d<-rad)return false;
    return dot(v,v)-d*d<sq((d+rad)*r*1.094+rad);
}
inline Geo ground(bool local){
    return assets.make("rice slope"+str(local),[&](Mesh&g){
        g.sheet(251,301,[&](float u,float v){
            float x=(u-.5)*93.1,z=(v-.75)*93.1;
            return V(x,local?-.034:landscape(x,z)-.061,z);
        },41,54);
    });
}
inline void farmland(Show&s,bool growth,float time,float level=1){
    float rad=growth?14.7:28;
    auto model=ground(growth);
    if(growth)s.b.put(model,ident(),Surface(0x856426,.53,.031).map(Moss,.737,1.16));
    int fx=floor(s.eye.x),fz=floor(s.eye.z),er=ceil(rad);
    for(int i=fx-er;i<=fx+er;i++)for(int j=fz-er;j<=fz+er;j++){
        v3 c=V(i,0,j);
        float l=simd_length(c.xz-s.eye.xz);
        if(l>rad+.17)continue;
        if(growth&&(abs(i)+abs(j)<2))continue;
        if(!growth)c.y=landscape(i,j);
        if(!coneContains(s,c+Y*.631f,2.27))continue;
        Random r(uint(i)*54571U+uint(j)*21101U+219);
        float age=r.f(),tone=r.range(.681,1.219);
        int lod=l<4.47?2:l<10.61?1:0;
        float h1=growth?ss(level,.013+.373*age,.791+.391*age):1;
        float height=h1*r.range(.939,1.019);
        if(growth&&height<.01)continue;
        float offset=growth?0:.31*ss(l,15,rad);
        auto root=T(c)*Ry(PI*.5*r.rint(4))*S(1,height-offset,1);
        int type=r.rint(9);
        for(int m=0;m<=1;m++){
            auto color=m?lin(0xf5be59):lin((i+j)%5?0xc49c36:0xd29921);
            if(growth)color=mix(lin(0x648522),color,ss(h1,.39,1));
            auto mat=Surface(color*tone,.534,.061,m?.073:.016).shape(EarField,Q(m,growth?0:1,level,time)).move(21,r.f());
            s.b.put(tillers(type,lod,m),root,mat);
        }
    }
    if(!growth){
        auto bluff=assets.make("farmland under grass",[](Mesh&g){
            g.sheet(167,186,[](float u,float v){
                float z=(v-.571)*57,x=(u-.5)*51;
                return V(x,landscape(x,z)+.366+.117*hnoise(x*7.41,z*6.33),z);
            },23,24);
        });
        s.b.put(bluff,ident(),Surface(0xbe8027,.736,.031,.033).map(Moss,.526,.839));
    }
}
inline void summer(Show&s,float t,float ev,float amber){
    daylight(s,ev,.47);
    s.w.sun=vec4(norm(V(.511,.361,-.913)),.026);
    s.w.key=vec4(mix(V(2.213,2.106,1.77),V(4.371,2.197,.767),amber),ev);
    s.w.dome=Q(.166,.203,.241,0);
    s.w.soil=Q(.151,.083,.029,0);
    s.w.grade=Q(1.017,.987,.957,1.034);
    s.w.env=Q(Harvest,-.373,2.271,1.236);
    s.w.sky=Q(.426,.941,.997,.913);
    s.w.haze=Q(.629,.366,.157,.013f);
    s.w.horizon=Q(.746,.396,.21,0);s.w.zenith=Q(.029,.071,.106,0);
    s.w.fog=Q(.024,1.311,.163,.31);
    s.w.wind=Q(.891,.217,-.617,38);
    s.w.bloom=Q(.187,.076,.269,.074);
    s.w.custom[4]=Q(1.617,.097,0,.021);
}
void shootUp(Show&s,float v){
    float t=v*3.75;
    float g=ss(v,-.016,.741),h=ss(v,.491,.963);
    v3 p=keyGrain(g,h,t);
    summer(s,t,.914,ss(v,.43,.911));
    s.w.env.w=.876;s.w.sky.x=.537;
    s.w.fog.x=.024;
    s.w.haze.w=.0131;
    s.w.custom[4]=Q(1.763,.047,0,.021);
    mature(s.b,ident(),g,h,1.174,.026*sin(t*2.36),.041,0,2);
    auto orbit=film::drift(v);
    float z=1.-ss(v,.361,.947);
    v3 eye=p+path({V(-.291,.117,.141),V(-.243,.079,.319),V(-.247,.013,.516),V(.124,.063,.633),V(.244,.096,.37),V(.137,.066,.297)},orbit);
    v3 look=p+V(.013*sin(v*7.41),-.041*sin(v*3.19),.013*sinf(v*7.34));
    eye.y=max(.053f,eye.y);
    s.look(eye,look,53.31+6.1*sin(PI*v),-37.*sq(1-v)+6.14*sin(v*PI),len(eye-p),.0031+.0014*z);
    s.shadow(V(.17,.71,.094),2.96,7.13);
    s.near=.0031;
    farmland(s,true,t,v);
    Random r(134681);
    for(int i=0;i<78;i++){
        float rad=r.range(.411,1.619);
        float a=i*2.399963f+.031;
        v3 base=circle(a,0,rad);
        float growth=ss(v,.071+r.f()*.183,.754+.267*r.f());
        float ripe=ss(v,.591+.127*r.f(),.974+.17*r.f());
        float size=r.range(.651,1.019);
        if(base.z>0&&fabs(base.x)<.571)continue;
        if(base.z>0&&fabs(base.x)<.753)continue;
        mature(s.b,T(base)*Ry(r.range(-1.33,1.41)),growth,ripe,size,.047*sin(t*2.47+a)+.071*cos(a),.116*cos(1.74*t-a),i,0);
    }
    s.lamp(p+V(.171,.207,-.296),0xffb64c,.31,.146,1.941);
    s.lamp(p+V(-.227,.117,.241),0xffe8bd,.061,.114,1.817);
    dustIn(s,V(.043,.674,.011),V(1.814,1.719,1.471),1279,.00133,0xffcb67,.943,4912,.193);
    glow(s,p,.591,0xffd379,ss(v,.113,0)*1.31);
    // Chunked soil and the empty sheaths give scale at the base of the plant.
    for(int i=0;i<1293;i++){
        v3 q=r.box(V(1.39,0,1.47));q.y=-.017+r.range(-.011,.004);
        float size=r.range(.0023,.0181);
        s.b.put(pearl,T(q)*Ry(i*.179)*S(size*1.31,size,size*.61),Surface(0x875431,.671,.031).map(Basalt,.773,1.13));
    }
    s.shutter=.573;
}
}
namespace earth {
inline void ochre(Show&s){
    auto g=assets.make("tillage",[](Mesh&m){
        m.sheet(156,147,[](float u,float v){
            float x=(u-.5)*1.84,z=(v-.5)*1.86;
            float bump=.043*fbm(x*11,z*11,5,374)-.024;
            return V(x,-.008+bump+.004*sin(72*x+55*z),z);
        },2,2);
    });
    s.b.put(g,ident(),Surface(0x875936,.847,.017).map(Crag,.767,1.19));
}
inline void huskwind(Show&s,float t,float wave){
    Random r(4273);
    for(int i=0;i<2681;i++){
        float x=r.range(-9.46,9.46);
        float z=r.range(-20.7,16.73);
        float angle=r.f()*TAU;
        float delay=(11.91f-z)/7.9f+r.range(-.217,.793);
        float q=t-delay;
        float duration=r.range(.771,3.77);
        float u=sat(q/duration);
        bool high=i%19==0;
        float lift=r.range(.47,2.82)*(high?2.141:1.);
        if(u<=0||u>=1)continue;
        float y=landscape(x,z)+.86+lift*4*u*(1-u);
        v3 p=V(x,y,z)+V(.671*sq(q)+.163*sin(angle+q*7.7),.077*cos(angle+4*q),-.93*q);
        float power=r.range(.411,1.491)*fade(u,0,.17,.77,1);
        if(!coneContains(s,p,.371)||len(p-s.eye)<.317)continue;
        float l=r.range(.0123,.0477);
        Mat m=T(p)*Rz(angle+t*3.47)*Ry(angle*.741+.757*t)*Rx(t*3.1+angle)*S(l);
        s.b.put(paddy(1),m,(high?thread:husk).emit(power));
        if(high||i%7==0)glow(s,p,.081,0xffc057,.157*power);
    }
}
inline void rushWind(Show&s,float v){
    float w=film::drift(v),t=5*v;
    float rise=ss(v,.281,.871),sun=ss(v,.241,.913);
    v3 eye=path({V(-1.17,1.537,17.73),V(-.63,1.347,11.71),V(1.33,1.391,5.79),V(2.17,1.53,-.068),V(1.771,2.91,-4.171),V(-.441,4.191,-7.163),V(-3.241,4.274,-9.247)},w);
    eye.y+=landscape(eye.x,eye.z);
    v3 p=eye+V(.241-.631*w+.213*sin(w*8.41),-.089-.204*rise+.031*sin(w*11),-2.43);
    s.look(eye,p,62.16+17.67*sin(v*PI),8.146*sin(PI*(2.41*w-.23))*(1.-rise)+.86,2.76+14*rise,.013);
    s.shutter=.461;
    summer(s,t,.817,.934);
    s.w.haze.w=.0118;
    s.w.env.w=.981+sun*.439;
    s.shadow(eye-Z*4.17-Y*1.47,13.7+14.31*rise);
    farmland(s,false,t);
    huskwind(s,t,1);
    dustIn(s,V(0,3.13,-2.38),V(21.71,6.17,32.61),7319,.00437,0xffcd7f,1.417,912,.417);
    v3 sky=eye+V(4.336,1.47,-9.39);
    glow(s,sky,4.3,0xffae4c,.171*sun);
    glow(s,sky,.791,0xffe1af,1.056*sun);
    s.near=.013;
}
}
