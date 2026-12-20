#pragma once
#include "temple.h"
namespace du {
constexpr float HINGE=16.1f, GATE_Z=8.0f, GATE_H=43.6f, HEAD=22.55f, MASK=19.65f;
const Surface doorWood=Surface(0x922919,.356,.235,.079).map(Flake,.693,1.09,.81,5.4);
const Surface lead=Surface(0x826c59,.383,.803,.016).map(Rust,.633,.93,2,2);
const Surface basalt=Surface(0xb1ac9d,.372,.281,.016).map(Basalt,.856,1.237,2,2);
const Surface graymetal=Surface(0x706258,.296,.84,.044).map(BronzeOx,.73,1.12);
const Surface patina=Surface(0xa1804d,.38,.716,.049).map(BronzeOx,.668,.994);
const Surface cutgold=Surface(0xefbe77,.28,.847,.062).map(Rust,.49,1.172,2,2);
const Surface smokeGold=Surface(0xdbae5f,.32,.62,.064).map(Rust,.26,.87,1,1);
const Surface relief=Surface(0xfff1d3,.449,.404,.196).map(Taotie,.987,.617).shape(Carving);
// The guardian mask is built in relief, with curved horns, eyebrows, flaring muzzle,
// tusks, and a 3D continuation around both broken edges of the seam.
struct MaskPlate {
    static float sculpted(float u,float v,const Bytes &px,int n){
        float x=fabsf(u-.5f),y=v;
        float a=x*388.f,b=y*388.f;
        auto oval=[&](float xc,float yc,float w,float h,float r=0.f){
            float X=a-xc,Y=b-yc;return expf(-sq((X-r*Y)/w)-sq((Y+r*X)/h));
        };
        float plinth=.247f+.48*oval(0,180,173,142);
        float cheek=.74*oval(66,207,37,61,.27)+.7*oval(110,176,46,33,-.23);
        float bull=1.01*oval(0,206,26,77)+1.03*oval(0,244,76,28)-.53*oval(42,235,12,11);
        float brow=1.686f*oval(75,133,64,18,.491)+.637*oval(52,133,48,40,.37);
        float socket=1.07*oval(75,169,22,21,.13)-.59*oval(75,174,34,31);
        float jaw=.64*oval(0,264,84,13)+.47*oval(0,315,91,18);
        float fang=.9*oval(87,284,14,34,.061)+.63*oval(20,286,9,26);
        float hd=sqrtf(sq(a-120)+sq((b-75)*.937));
        float horn=1.08f*expf(-sq((hd-48.f)/26.f))*ss(b,153,75);
        float curl=1.1f*oval(143,91,22,27,-.4)+.373*oval(116,30,59,24,.061);
        float ramp=ss(x,.5,.467)*ss(y,.003,.044)*ss(y,.998,.961);
        int xx=std::clamp(int(u*n),0,n-1),yy=std::clamp(int(v*n),0,n-1);
        auto avg=[&](int x,int y){int idx=(std::clamp(yy+y,0,n-1)*n+std::clamp(xx+x,0,n-1))*4;return (.39f*px[idx]+.46f*px[idx+1]+.15f*px[idx+2])/255.f;};
        float g=.42f*avg(0,0)+.145f*(avg(-1,0)+avg(1,0)+avg(0,-1)+avg(0,1));
        float broad=fbm(x*63,y*63,4,477);
        return (.27f+(plinth+cheek+bull+brow+socket+jaw+fang+horn+curl)*.837f*ramp)+(g-.33f)*.247f*ramp+(broad-.51f)*.042f;
    }
    static Geo side(int sign,int lod){
        return assets.make("door_mask"+str(sign)+"_"+str(lod),[&](Mesh&m){
            int nt=lod>=3?1024:lod==2?640:256;
            static std::map<int,Bytes> plates;
            if(plates[nt].empty())plates[nt]=readBitmap("assets/art/taotie.png",nt,nt);
            const auto& px=plates[nt];
            int seg=lod>=3?336:lod==2?172:lod?76:32;
            auto coord=[&](float u,float v){
                float tx=.5f+(sign<0?u-1:u)*.5f;
                float depth=sculpted(tx,1.f-v,px,nt);
                return V((tx-.5f)*MASK,(v-.5f)*MASK,depth);
            };
            m.sheet(seg,2*seg,coord);
            for(auto& v:m.v)v.pos.w=.5f*(v.pos.w+(sign>0?1:0));
            for(int i=0;i<4;i++){
                int n=seg*(1+i%2);
                auto edge=[&](float u){
                    switch(i){
                        case 0:return coord(u,0);
                        case 1:return coord(1,u);
                        case 2:return coord(1-u,1);
                        default:return coord(0,1-u);
                    }
                };
                for(int j=0;j<n;j++){
                    v3 a=edge(float(j)/n),b=edge(float(j+1)/n);
                    m.plane(a,b,V(b.x,b.y,-.19),V(a.x,a.y,-.19),.03,.14);
                }
            }
        });
    }
};
const Batch& lid(int lod){
    return cached("fury"+str(lod),[&](Batch&b){
        vector<v3> v={V(-1.44,.511,-.11),V(-1.14,.299,.43),V(-.61,.445,.776),V(.14,.744,.991),V(.776,.964,.694),V(1.316,1.01,.301),V(1.753,.658,-.08),V(2.06,.621,-.47)};
        int N=lod>=2?82:27;
        auto g=assets.make("v-brow"+str(lod),[&](Mesh&m){
            sweep(m,N,lod>=2?24:11,[&](float u){return spline(v,u);},[](float u){return .404f+.064f*sinf(PI*u)-.259f*powf(u,4.f);},true,2.88);
        });
        b.put(g,ident(),Surface(0xecab68,.417,.694,.087).map(BronzeOx,.612,.971,1,2));
        auto lower=assets.make("v-cheek"+str(lod),[&](Mesh&m){
            sweep(m,N,lod>=2?19:9,[&](float u){
                return path({V(-1.71,-.64,-.45),V(-1.12,-.58,.08),V(-.44,-.761,.306),V(.33,-.813,.314),V(1.038,-.414,.048),V(1.571,.23,-.406)},u);
            },[](float u){return .099f+.098f*sinf(PI*u);});
        });
        b.put(lower,ident(),patina);
        if(lod>=1){
            auto trim=assets.make("v-edge"+str(lod),[&](Mesh&m){
                for(int j:{-1,1})tube(m,N,6,[&](float t){
                    float r=.404f+.064f*sinf(PI*t)-.259f*powf(t,4.f);return spline(v,t)+V(j*-.136*r,j*.635*r,r*.756);
                },.047);
                for(int k=1;k<9;k++){
                    float s=.055+.093*k;
                    tube(m,19,6,[&](float t){
                        v3 q=spline(v,s+(t-.5)*.042f);
                        v3 p=spline(v,s);
                        float r=.405+.064*sin(PI*s)-.259*powf(s,4);
                        float y=(t-.5)*1.01;
                        return p+(q-p)*cosf(t*PI*4)+V(0,y*r,r*sqrtf(1-y*y));
                    },.033);
                }
            });
            b.put(trim,ident(),cutgold.emit(.212));
        }
    });
}
const Batch& ringFangs(int lod){
    return cached("ringFangs"+str(lod),[&](Batch&b){
        auto tooth=assets.make("upperFang"+str(lod),[&](Mesh&m){
            sweep(m,lod>=2?68:22,lod>=2?34:13,[&](float u){
                return path({V(-.15,-1.6,-1.79),V(0,-.998,-.68),V(.029,-.74,.29),V(.147,-.51,.64),V(.301,.253,.793),V(.301,1.01,.51),V(.296,1.746,.02)},u);
            },[&](float t){return .011f+.757f*(1-t)*(.87f+.154f*sinf(t*PI))+.017*sinf(t*PI*23.f)*sinf(t*PI);},false,1.7);
        });
        b.put(tooth,ident(),Surface(0xf2c977,.298,.746,.13).map(BronzeOx,.371,1.12));
        b.put(ball,T(0,-.95,-1.13)*Rz(.133)*S(.916,1.091,.828),patina);
        b.put(ringGeo(.152,lod>=2?74:27,lod>=2?18:8),T(0,.149,-.057)*Rz(PI*.5)*S(.732),oxide);
        if(lod>=1)for(int i:{-1,1})b.put(ringGeo(.091,42,8),T(.46*i,.055,-.018)*Rz(PI*.5)*S(.61),cutgold);
    });
}
inline Mat doorRoot(float sign,float phase) {
    float a=phase*(1.264f+.046f*sign);
    return T(sign*HINGE,0,GATE_Z)*Ry(-a*sign)*T(-sign*(HINGE-.024f),0,0);
}
// Parameters local to a closed leaf. +Z is outside.
inline v3 eyePos(int k){return V(k*.1915*MASK,HEAD+.06265*MASK,2.184);}
inline v3 studPos(int k,int x,int y){return V(k*(1.478f+x*1.68f),3.014f+y*4.708f,1.047);}
inline v3 handlePos(int k){return V(k*4.355f,HEAD-4.56f,2.71f);}
const Batch& stud(int lod){
    return cached("stud"+str(lod),[&](Batch&b){
        b.put(lod>=2?ball:pearl,S(.404,.404,.366),cutgold);
        if(lod){
            b.put(lod>=2?roundPost:pin,Rx(PI*.5)*S(.456,.159,.456),patina);
            if(lod>=2){
                b.put(ringGeo(.076,32,7),T(0,0,.061)*Rx(PI*.5)*S(.429),gilt.emit(.082));
                b.put(ringGeo(.037,24,5),T(0,0,.276)*Rx(PI*.5)*S(.266),brass);
                b.put(ringGeo(.048,32,6),T(0,0,.218)*Rx(PI*.5)*S(.329),oxide);
                auto floret=assets.make("stud.floret",[&](Mesh&m){
                    for(int i=0;i<12;i++){
                        Mat a=Rz(i*TAU/12);
                        m.append(*pearl,a*T(0,.459,-.038)*S(.097,.161,.064));
                    }
                });
                b.put(floret,ident(),patina);
            }
        }
    });
}
const Batch& leaf(int sign,int lod){
    return cached("gateLeaf"+str(sign)+"L"+str(lod),[&](Batch&b){
        Mat m=S(sign,1,1);
        float base=.41f,center=(GATE_H+base)*.5f;
        b.box(m,V(8.072,center,-.15),V(16.087,43.185,1.84),umber.texUV(Q(6,10,0,0)));
        for(int i=0;i<11;i++){
            float a=1.452f,x=.059+a*(i+.5);
            Geo slab=lod>=2?bevelBox(.017f,2):cube;
            b.put(slab,m*T(x,center,.738)*S(a-.019,42.974,.368),doorWood.texUV(Q(.7,8,.356*i,2.48*rnd(i*7))).scale(.748f+.38f*rnd(i+34)));
        }
        for(int j:{0,1}){
            float x=j?15.735:.39f;
            b.box(m,V(x,center,.993),V(.674,43.29,.301),patina.texUV(Q(.289,12,0,0)));
            b.box(m,V(x,center,1.167),V(.43,43.29,.077),trim(.119,9,.092));
            b.box(m,V(x-.283,center,1.153),V(.092,43.37,.111),cutgold);
            b.box(m,V(x+.283,center,1.153),V(.092,43.37,.111),cutgold);
            float y=j?GATE_H-.449f:.829;
            b.box(m,V(8.041,y,1.047),V(16.053,.91,.287),patina);
            b.box(m,V(8.041,y,1.199),V(15.878,.682,.077),scroll(3.92,.173,.19));
            if(lod>=2)for(int q=0;q<36;q++)b.put(pearl,m*T(x,1.389+1.162*q,1.216)*S(.079,.079,.065),gold);
        }
        for(int j=0;j<9;j++){
            v3 p=studPos(sign,0,j);
            b.box(m,V(8.099,p.y,-1.163),V(16.15,.696,.336),graymetal);
            b.box(m,V(8.099,p.y,.93),V(15.232,.327,.138),oxide.texUV(Q(5,.18,0,0)));
            for(int k=0;k<9;k++){
                auto u=studPos(sign,k,j);
                if(k<6&&fabsf(u.y-HEAD)<10.63f)continue;
                b.add(stud(lod),T(u));
            }
        }
        // Carved backplates and a raised square frame.
        float hw=MASK*.5;
        b.box(m,V(hw*.5,HEAD,1.266),V(hw,2*hw,.618),oxide);
        for(int j=0;j<2;j++){
            float y=HEAD+(hw+.031)*(j*2-1);
            b.box(m,V(hw*.5,y,1.545),V(hw+.21,.453,.496),patina);
            b.box(m,V(hw*.5,y,1.786),V(hw+.18,.243,.094),cutgold);
            if(lod>=1)for(int n=0;n<15;n++)b.put(pearl,m*T(.268+n*.657,y,1.87)*S(.072),gold);
        }
        b.box(m,V(hw,HEAD,1.539),V(.527,2*hw,.561),patina);
        b.box(m,V(hw,HEAD,1.829),V(.338,2*hw,.103),cutgold);
        b.put(MaskPlate::side(sign,lod),T(0,HEAD,1.257),relief);
        // Cast spearheads, straps and dovetail plates on the hinge.
        for(int j=0;j<4;j++){
            float y=5.38+11.179*j;
            for(int k:{-1,1})b.box(m*T(14.61,y,1.128)*Rz(.322*k),V(0,0,0),V(3.072,.283,.32),oxide);
            b.box(m,V(14.61,y,1.276),V(3.089,.325,.305),scroll(.82,.082,.144));
            b.put(cube,m*T(12.786,y,1.246)*Rz(.785)*S(.874,.874,.41),brass);
            b.put(post,m*T(16.004,y,0)*S(.749,2.39,.749),oxide);
        }
        b.add(lid(lod),T(eyePos(sign)+Z*.77f)*m);
        b.add(ringFangs(lod),T(handlePos(sign)+Z*.848f)*m);
    });
}
const Batch& ironKnocker(int lod){
    return cached("knocker"+str(lod),[&](Batch&b){
        float R=2.683;
        Mat m=T(0,-R,0)*Rx(PI*.5);
        b.put(ringGeo(.135f,lod>=2?152:36,lod>=2?34:9),m*S(R),cutgold.texUV(Q(9.39,1.082,0,0)));
        if(lod>=1){
            for(int s:{-1,1}){
                for(int n=0;n<5;n++){
                    float t=s*(.46f+n*.101f);
                    Mat q=T(0,-R,0)*Rz(t)*T(0,R,0)*Rz(PI*.5);
                    b.put(lod>=2?roundPost:post,q*S(.383,n==2?.131:.064,.383),n==2?patina:gilt);
                }
            }
            for(int j=0;j<=10;j++){
                Mat q=T(0,-R,0)*Rz(PI+(j-5)*.1941)*T(0,R,0);
                b.put(pearl,q*T(0,0,.336)*S(.107,.147,.091),oxide);
                if(lod>=2) b.put(ringGeo(.18,16,5),q*T(0,0,.354)*Rx(PI*.5)*S(.147),gilt.emit(.162));
            }
            Mat a=T(0,-2*R,0)*Rz(PI*.5);
            b.put(roundPost,a*S(.43,1.382,.43),scroll(1,.51,.098));
            b.put(ball,T(0,-2*R-.343,0)*S(.319,.625,.345),patina);
        }
    });
}
void doors(Show&s,Mat root,float open,float heat,float swing,int lod=2,bool lights=true){
    float sc=len(dir(root,Y));
    for(int j:{-1,1}){
        Mat door=root*doorRoot(j,open);
        s.b.add(leaf(j,lod),door);
        // Relief plate was cast in two leaves. Each socket, bell and ring travels with its leaf.
        float glint=heat*(1+.046*sin(s.t*17+j));
        Mat head=door*T(eyePos(j)+Z*.782f)*Rz(.179*j)*Ry(.155*j);
        s.b.put(lod>0?sph:ball,head*S(1.046,.867,.662),Surface(0xf4ba4c,.18,.59,.183+.55*glint).map(BronzeOx,.562,.84).shape(Eye,Q(glint,0,0,0)));
        s.b.put(lod>0?ball:pearl,head*T(0,0,.621)*S(.185,.489,.083),Surface(0x2b1b0f,.13,.56,.02));
        s.b.put(ringGeo(.078,lod>=2?88:28,9),head*T(0,0,.619)*Rx(PI*.5)*S(.209,.359,.509),gilt.emit(.248+7.13*glint));
        s.b.put(ringGeo(.058,lod>=2?96:20,8),head*T(0,0,.258)*Rx(PI*.5)*S(.968,.94,.831),smokeGold.emit(.127+1.27*glint));
        v3 eye=point(head,V(0,0,.783));
        if(glint>.001){
            glow(s,eye,3.39f*sc,0xff3b04,.267*glint);
            glow(s,eye,1.67f*sc,0xffa71d,.264*glint);
            if(lights)s.lamp(eye+dir(head,Z*.517f),0xff620a,7.161f*glint*sc*sc,sc*.73f,sc*9.2f);
        }
        s.b.add(ironKnocker(lod),door*T(handlePos(j)+Z*.848f)*Rz(j*.021f*swing)*Rx(-.176-.986*swing));
        if(lights){
            s.lamp(point(door,V(j*15.68,14.12,5.6)),0xff7626,132*sc*sc,sc*1.93,sc*19.7);
            s.lamp(point(door,V(j*8.86,36.7,6.62)),0xff7b2a,137*sc*sc,sc*1.873,sc*19.23);
        }
    }
}
Geo shackle(int lod){
    return assets.make("shackle"+str(lod),[&](Mesh&m){
        // An oval forged link, long axis along X. Adjacent links alternate planes.
        int n=lod==3?88:lod==2?40:lod==1?20:10;
        sweep(m,n,lod==3?19:lod==2?11:lod?7:4,
            [](float t){float a=t*TAU;return V(.617*sinf(a)+.059*tanhf(sinf(a)*7),.348*cosf(a),.008*sinf(a*2)+.006*cosf(6*a));},
            [](float t){return .133f+.026*pulse(t,.506,.063)+.0028f*sin(t*TAU*7);},false,2.68);
    });
}
template <class P> void chainAlong(Batch&b,Mat root,P path,float scale,int count,float twist,int lod,Surface surf=lead){
    for(int j=0;j<count;j++){
        float u=(j+.5f)/count,step=.484f/count;
        v3 x=norm(path(u+step)-path(u-step));
        v3 z=norm(cross(x,fabsf(x.y)>.94f?Z:Y));v3 y=cross(z,x);
        Mat m=root*basis(x,y,z,path(u))*Rx(PI*.5*(j%2)+twist+.076*sin(j*3.4))*S(scale);
        b.put(shackle(lod),m,surf.seedAt(j*.36).scale(.844+.34*rnd(j*17)));
        if(lod>=3&&j%3==2)b.put(post,m*T(0,-.35,0)*Rz(PI*.5)*S(.171,.254,.171),oxide);
    }
}
void chain(Batch&b,Mat root,v3 a,v3 c,float droop,float scale,int lod=1,float twist=0,Surface metal=lead){
    int count=max(1,int((len(a-c)+2.47f*droop*droop/max(.1f,len(a-c)))/(scale*1.111f)));
    chainAlong(b,root,[&](float t){return mix(a,c,t)-Y*(droop*4*t*(1-t));},scale,count,twist,lod,metal);
}
inline v3 gateChain(int j,int i,float u,float release,float ring,float tm){
    float t=release, a=ring;
    v3 c=V(j*(i?19.52:21.17),i?40.17:9.38,i?14.18:13.89);
    v3 d=V(j*42.31,23.58,67.49);
    if(i)d=V(j*51.74,49.84,68.52);
    float amp=(i?16.7:7.42)*(1-.643*t)+.29*a*sin(12*tm-u*17)*expf(-tm*.57f);
    return mix(c,d,u)-Y*(4*u*(1-u)*amp)+X*(.29f*amp*j*sinf(PI*u));
}
void tension(Show&s,Mat root,float amount,float ringing,float tm,int lod=1){
    for(int j:{-1,1})for(int i=0;i<2;i++){
        auto path=[&](float u){return gateChain(j,i,u,amount,ringing,tm);};
        float scale=i?1.273:1.147;
        chainAlong(s.b,root,path,scale,i?51:49,.26+.216*ringing*sin(11*tm),lod,graymetal);
    }
}
}
