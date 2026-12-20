#pragma once
#include "galleries.h"
namespace court {
using namespace du;
const Surface engraved=Surface(0xb6956a,.297,.883,.187).map(BronzeOx,.491,1.347,3,1);
const Surface fleck=Surface(0x7b745f,.379,.737,.068).map(Rust,.668,1.23,3,1);
const Surface luminescent=Surface(0x66bbce,.287,.374,1.721).map(Marble,.457,.751);
inline Geo fillet(float width,int n=144,int sides=9){return ringGeo(width,n,sides);}
inline void rim(Batch&b,Mat m,float r,float z,float w,Surface mat,int lod){
    b.put(fillet(w/r,lod>=2?192:lod?96:54,lod==2?13:lod?7:5),m*T(0,0,z)*Rx(PI*.5)*S(r),mat);
}
const Batch& mirrorMount(int lod){
    return cached("disc base "+str(lod),[&](Batch&b){
        auto g=lathe("sacred mirror"+str(lod),{U(.973,.03),U(.962,.051),U(.984,.074),U(1.033,.064),U(1.043,.106),U(1.21,.104),
            U(1.23,.083),U(1.287,.126),U(1.31,.117),U(1.314,-.131),U(1.264,-.148),U(1.209,-.134),U(1.14,-.081),U(1.043,-.061),U(.967,-.121),U(.973,.03)},lod==2?164:lod?84:32,false,lod==2?3:1);
        b.put(g,Rx(PI*.5),engraved);
        for(float r:{.968f,1.016f,1.061f,1.226f,1.276f,1.302f}){
            rim(b,ident(),r,r>1.058?.111:.073,r<1.03?.013:.016,r<1.03?smokeGold:gilt,lod);
        }
        rim(b,ident(),.962,.027,.006,luminescent,lod);
        auto key=[&](int j,float r,float width,float z,float count){
            auto a=assets.make("mirror border"+str(j)+str(lod),[&](Mesh&m){
                m.sheet(lod==2?513:lod?192:84,lod?7:2,[&](float u,float v){
                    float a=u*TAU,d=r+(v-.5)*width;
                    return V(d*sin(a),d*cos(a),z+.003*sinf(v*PI));
                },count,1);
            });
            return a;
        };
        b.put(key(0,1.137,.133,.113,12),ident(),inlay.emit(.391));
        b.put(key(1,1.245,.064,.127,42),ident(),trim(1,1,.47));
        b.put(key(2,.994,.038,.081,37),ident(),teal.emit(.196));
        int steps=lod==0?24:72;
        for(int j=0;j<steps;j++){
            Mat m=Rz(TAU*j/steps);
            auto high=lod>=2?ball:pearl;
            b.put(high,m*T(0,1.029,.099)*S(.014,.014,.021),j%3?gilt:jade);
            b.put(high,m*T(0,1.293,.142)*S(.017,.017,.021),j%6?darkSilver:hotCopper);
            if(!lod)continue;
            b.box(m,V(0,1.218,.133),V(.004,.046,.009),smokeGold);
            if(j%3==0){
                b.put(post,m*T(0,1.371,0)*S(.038,.11,.039),oxide);
                b.put(high,m*T(0,1.434,0)*S(.041,.057,.041),gilt);
                b.put(ringGeo(.119,31,6),m*T(0,1.389,0)*Rx(1.571)*S(.074),patina);
            }
        }
        for(int j=0;j<4;j++){
            Mat m=Rz(j*PI*.5)*T(0,1.167,.123);
            b.put(lod?roundPost:post,m*Rx(1.57)*S(.154,.068,.154),patina);
            rim(b,m,.143,.048,.009,worn,lod);
            for(int k:{-1,1}){
                b.put(MaskPlate::side(k,lod==2?1:0),m*T(0,0,.067)*S(.01346,.01346,.029),relief);
                b.orb(point(m,V(k*.049,.014,.123)),.01,fire(0xff5e18,1.85),pearl);
            }
            b.put(ringGeo(.089,32,7),m*T(0,-.084,.141)*Rx(PI*.5)*S(.071),gilt);
        }
    });
}
const Batch& starWheel(int lod,int which=0){
    return cached("celestial turning ring"+str(lod)+str(which),[&](Batch&b){
        float r=which==0?1.533:1.719,width=which?.033:.048;
        for(int k:{-1,1})rim(b,ident(),r+k*width,0,.009,k>0?worn:patina,lod);
        int n=which==0?64:96;
        for(int i=0;i<n;i++){
            Mat m=Rz(i*TAU/n);
            if(i%8==0){
                b.put(pin,m*T(0,r,0)*Rx(1.571)*S(.053,.059,.053),teal);
                b.put(lod?ball:pearl,m*T(0,r,.016)*S(.027,.028,.052),gilt);
                if(lod){
                    for(int k=0;k<3;k++){
                        auto p=m*T(.058,1.516+k*.033,.02);
                        int v=(i/8) & (1<<k);
                        if(v)b.box(p,V(0,0,0),V(.127,.009,.007),worn);
                        else for(int l:{-1,1})b.box(p,V(l*.038,0,0),V(.046,.009,.007),worn);
                    }
                }
            }else{
                b.box(m*T(0,r,0)*Rz(i%2?.167:-.167),O,V(.011,width*2,.017),i%3?patina:gilt);
            }
        }
        if(lod&&which==0){
            for(int i=0;i<8;i++){
                Mat m=Rz((i+.48)*TAU/8);
                auto g=assets.make("large filigree panel"+str(lod),[&](Mesh&m){
                    m.sheet(lod==2?81:23,9,[](float u,float v){
                        float a=(u-.5f)*.48f,r=1.533f+(v-.5f)*.081f;
                        return V(r*sin(a),r*cos(a),.027+.019*sin(v*PI));
                    },1,.36);
                });
                b.put(g,m,trim(1,.771,.341));
                Mat face=m*T(0,1.533,.048);
                b.put(pin,face*Rx(1.57)*S(.073,.044,.073),patina);
                rim(b,face,.067,.024,.003,gilt,0);
                b.put(pearl,face*T(0,0,.043)*S(.033),i%2?hotCopper:luminescent);
            }
        }
    });
}
inline void oracle(Show&s,Mat m,float time,float power,int lod=1,bool disk=true,float core=0,float turn=1,float churn=1,bool light=true){
    auto& b=s.b;
    b.add(mirrorMount(lod),m,.617+.346*power);
    for(int k:{0,1}){
        Mat orbit=m*Rz((k?-.089:.118)*turn*time+.37)*Ry((k?-.143:.113)*turn*sinf(.74*time))*Rx((k?.111:-.078)*turn);
        b.add(starWheel(lod,k),orbit,.647+.349*power);
    }
    if(disk){
        b.put(plane,m*T(0,0,.006)*S(1.957,1.957,1),Surface(0x213535,.313,.731).shape(WaterGlass,Q(power,churn,1.1,core)));
    }
    auto c=point(m);float r=len(dir(m,Y));
    if(light){
        s.lamp(point(m,V(0,0,.493)),0x61eafa,r*r*(.327+.939*power),r*.371,r*4.7);
        for(int k:{-1,1})s.lamp(point(m,V(.82*k,.04,.421)),0xff852a,r*r*(.217+.167*power),r*.34,r*3.86);
    }
    Random rng(411);
    for(int i=0;i<(lod>1?826:374);i++){
        float f=rng.f(),age=frac(f+.278*time);
        float offset=rng.range(.11,.93);
        float a=TAU*rng.f()+time*churn*rng.range(.427,1.096);
        float y=rng.range(-.53,.33);
        float rad=.961+age*y;
        v3 p=point(m,V(rad*sin(a),rad*cos(a),age*.392*offset+.04));
        v3 vel=dir(m,V(cos(a),-sinf(a),0))*(.036f*churn*offset);
        s.mote(p,r*rng.range(.00067,.0053),lin(i%3?0xffa643:0xffedd1)*rng.range(.89,4.876)*power*fade(age,0,.029,.419,1),.979,3,vel);
    }
}
inline void polish(Show&s,float y=0,int mat=Slate,float size=2.81f,float gloss=1){
    s.water=true;
    s.w.water=Q(y,.001,0,0);
    s.w.ocean=Q(.73,gloss,.147,.88);
    s.w.seaColor=Q(.087,.081,.119,1);
    s.w.custom[5].z=mat;s.w.custom[5].w=size;
}
}
