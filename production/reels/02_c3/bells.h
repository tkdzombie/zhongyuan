#pragma once
#include "director.h"
namespace du {
const Surface oldCast=Surface(0xbd8457,.368,.891,.088).map(BronzeOx,.519,1.41,3,1.3);
const Surface verde=Surface(0x426e64,.403,.669,.083).map(BronzeOx,.411,1.57,1,1);
const Surface worn=Surface(0xffcb8b,.278,.884,.107).map(Rust,.376,1.016,3,1);
const Batch& castBell(int lod,bool imperial=false){
    return cached("fengling "+str(lod)+str(imperial),[&](Batch&b){
        // Turned shell and rolled lip, with a real hollow interior. The bell hangs from its double eye.
        vector<v2> rim={U(.271,-.551),U(.267,-.531),U(.237,-.496),U(.217,-.402),U(.188,-.168),U(.16,-.139),U(.056,-.119),U(.019,-.118),
                        U(.017,-.093),U(.148,-.101),U(.181,-.117),U(.203,-.147),U(.219,-.218),U(.236,-.391),U(.259,-.468),U(.29,-.523),U(.303,-.548),U(.29,-.561),U(.271,-.551)};
        int sides=lod==2?136:lod?54:17;
        auto shell=assets.make("bell skin "+str(lod)+str(imperial),[&](Mesh&m){
            m.sheet(sides,lod>=2?109:lod?46:18,[&](float u,float v){
                v2 q=spline(rim,v);
                float a=u*TAU,h=ss(-q.y,.4,.546);
                float k=sin(a*6+1.57);
                return circle(a,q.y+h*(k-.11)*.01733f,q.x+sq(h)*.009f*k);
            },2.477,1, true);
        });
        b.put(shell,ident(),oldCast);
        for(int i=-1;i<=1;i+=2){
            Mat m=T(i*.036,-.047,0);
            b.put(ringGeo(.22,lod?33:9,lod==2?9:5),m*Rx(1.571)*S(.051),worn);
            if(lod){
                b.put(lod==2?ball:pearl,m*T(.067*i,-.016,0)*Rz(i*-.297)*S(.052,.028,.032),oxide);
                b.orb(point(m,V(.071*i,-.006,.029)),.0064,brass,pearl);
                if(lod==2)for(int k:{-1,1}){
                    wire(b,"bell horn"+str(k)+str(i),m,{V(.064*i,-.009,.023*k),V(.08*i,.01,.03*k),V(.054*i,.031,.039*k)},.0036,gilt,9,8);
                }
            }
        }
        for(int j=0;j<3;j++){
            float y=j==0?-.17:j==1?-.392:-.463;
            float r=j==0?.214:j==1?.239:.258;
            float h=j==0?.043:j==1?.067:.047;
            b.put(lod?roundPost:post,T(0,y,0)*S(r,h,r),j==1?scroll(4,.261,.129):trim(7,.431,.171));
            for(int k:{-1,1}){
                float rr=r*(k<0?1.027f:1.006f);
                b.hoop(Y*(y+h*.478f*k),rr,.023,worn,lod?sides:13,lod==2?8:4);
                if(lod==2)b.hoop(Y*(y+(h*.478f+.0073f)*k),rr*.997,.009,brass,96,6);
            }
        }
        if(lod>=1){
            for(int j=0;j<2;j++){
                auto lip=assets.make("curved lip "+str(lod)+"_"+str(j),[&](Mesh&m){
                    tube(m,sides,lod==2?11:6,[&](float v){
                        float a=TAU*v,k=cosf(6*a);
                        return circle(a,-.547+.017*k+.031*j,.301+.009*k-.012*j);
                    },j?.004:.0076);
                });
                b.put(lip,ident(),gilt);
            }
            auto pat=assets.make("bell makara "+str(lod),[&](Mesh&m){
                m.sheet(64,lod==2?16:6,[](float u,float v){
                    float a=u*TAU;
                    return circle(a,-.352+v*.154,.237-v*.016);
                },5,1.13);
            });
            b.put(pat,ident(),Surface(0xffc990,.367,.713,.166).map(Filigree,.884,1.937).shape(Carving));
            auto reeds=assets.make("bell hooks "+str(lod),[&](Mesh&m){
                for(int i=0;i<18;i++){
                    float a=i*TAU/18.;
                    tube(m,8,5,[&](float q){return circle(a,-.347+.146*q,.239-.016*q);},.0037);
                    if(i%3)continue;
                    tube(m,19,5,[&](float q){
                        float t=TAU*q;
                        return circle(a+.304*cosf(t),-.269+.071*sinf(t),.232-.008*sinf(t));
                    },.0046);
                }
            });
            b.put(reeds,ident(),gilt);
            for(int i=0;i<6;i++){
                Mat m=Ry(i*TAU/6);
                b.put(lod==2?ball:pearl,m*T(0,-.272,.229)*S(.053,.055,.014),verde);
                b.put(lod==2?ball:pearl,m*T(0,-.271,.242)*S(.028,.028,.012),worn);
                b.orb(point(m,V(0,-.271,.253)),.012,imperial?jade:oldCast,lod==2?ball:pearl);
            }
            for(int i=0;i<36;i++){
                Mat m=Ry(i*TAU/36);
                if(i%3)b.put(pearl,m*T(0,-.431,.254)*S(.009),oldCast);
                b.put(pearl,m*T(0,-.179,.216)*S(.008),worn);
                if(lod==2){
                    for(int k=0;k<3;k++)if(i%6==k||i%6==k+3){
                        for(int j=0;j<4;j++){
                            float y=-.219-.031*j;
                            b.put(pearl,m*T(0,y,.229+j*.003)*S(.008),smokeGold);
                        }
                    }
                }
            }
        }
    });
}
inline float ringWave(float seconds,float f){
    // First contact at t=0, followed by a decaying free swing.
    return seconds>=0?cosf(seconds*TAU*f)*expf(-seconds*1.57):ss(seconds,-.12f,0);
}
void windBell(Show&s,Mat m,float angle,float sway,float turn,int lod=2,bool leaf=true,bool light=true){
    Mat k=m*Rz(sway)*Ry(turn);
    float sc=len(dir(m,Y));
    s.b.add(castBell(lod,!leaf),k);
    auto &b=s.b;
    b.put(ringGeo(.127,lod?32:9,6),m*T(0,.05,0)*Rz(PI*.5)*S(.062),patina);
    b.put(post,m*T(0,.176,0)*S(.0082,.176,.0082),lacquer);
    Mat pend=k*T(0,-.117,0)*Rz(angle);
    b.put(lod>1?post:pin,pend*T(0,-.236,0)*S(.012,.458,.012),brass);
    b.put(lod>1?ball:pearl,pend*T(0,-.417,0)*S(.073,.062,.073),smokeGold);
    b.put(post,pend*T(0,-.483,0)*S(.03,.039,.03),gilt);
    if(leaf){
        Mat tail=pend*T(0,-.48,0)*Rz(-angle*.526)*Ry(1.413*sin(s.t*2.887));
        b.put(post,tail*T(0,-.079,0)*S(.005,.148,.005),vermilion);
        b.put(ball,tail*T(0,-.167,0)*S(.027,.041,.027),jade);
        b.put(ringGeo(.104,32,6),tail*T(0,-.209,0)*Rx(1.57)*S(.021),gilt);
        auto g=assets.make("wind leaf",[](Mesh&m){
            m.sheet(26,44,[](float u,float v){
                float w=.008+.099*powf(max(0.f,sinf(PI*v)),.872f)*(.34+.882*v);
                float x=w*(u*2-1);
                return V(x,-.223-.361*(1-v)-.03*sq(x/.083),.144*abs(x)+.052*sq(1.-v));
            });
        });
        b.put(g,tail,Surface(0xd99142,.318,.811,.219).map(Filigree,.94,1.171).shape(Carving));
        wire(b,"bronze leaf",tail,{V(0,-.227,.001),V(0,-.354,.009),V(0,-.458,.024),V(0,-.57,.053)},.004,worn,21,7);
        for(int j:{-1,1})silkenTail(b,tail*T(.01*j,-.207,.022)*Rz(-1.214+.114*j)*Ry(.106),.033,.584+j*.093,0xb21f13,j+7,lod,.766);
    }
    float f=ss(fabsf(angle),.337,.518);
    if(light){
        v3 p=point(pend,V(0,-.423,.017));
        s.lamp(p,0xff7022,(.08+.424*f)*sc*sc,sc*.137,sc*2.09);
        glow(s,p,sc*.288,0xff982b,.39*f);
    }
}
}
