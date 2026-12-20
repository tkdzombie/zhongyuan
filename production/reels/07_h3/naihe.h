#pragma once
#include "capital.h"
#include "barge.h"
namespace du {
inline float heightAt(float x){
    return 1.793f+15.127f*expf(-sq(x/41.27f))-.429f*ss(fabsf(x),56,83);
}
inline float tiltAt(float x){return atanf((heightAt(x+.015f)-heightAt(x-.015f))/.03f);}
inline Mat bridgeAt(float x,float z=0){return T(x,heightAt(x),z);}
const Surface flood=Surface(0x7d8791,.327,.18,.063).map(Slate,.741,1.25,3,1);
const Surface barrage=Surface(0x969991,.527,.137,.072).map(Masonry,.932,1.427,5,2);
const Surface cap=Surface(0xc1c1b1,.439,.186,.051).map(Stone,.892,1.13,2,1);
const Surface ochre=Surface(0x8d7962,.477,.153,.061).map(Plaster,.829,1.19,2,1);
const Batch& bridge(int lod){
    return cached("NaiHe"+str(lod),[&](Batch&b){
        // Five vaults, elliptical soffits, individual wedge stones and cutwaters.
        struct Span{float x,w,h;};
        vector<Span> spans={{-63.33,6.66,1.83},{-42.46,10.438,4.179},{0,23.671,14.127},{42.46,10.438,4.179},{63.33,6.66,1.83}};
        int i=0;
        float l=-85;
        for(auto a:spans){
            int n=(int)(a.w*3)+12;
            string k=str(i)+"_"+str(lod);
            auto arc=[&](float u,float r=0){
                float t=(u-.5f)*PI;
                return V(a.x+(a.w+r)*sinf(t),(a.h+r)*cosf(t),0);
            };
            auto root=[&](float x){return V(x,heightAt(x)-.589,0);};
            auto wall0=assets.make("vault"+k,[&](Mesh&m){
                m.sheet(n,2,[&](float u,float v){return mix(arc(u),root(arc(u).x),v);},2.1,.917);
            });
            auto under=assets.make("vault underside"+k,[&](Mesh&m){
                m.sheet(n,9,[&](float u,float v){return arc(u)+Z*(12.741f*(v-.5f));},2.351,3.71);
            });
            auto fill=[&](float x,float y,int id){
                auto wedge=assets.make("pier"+str(id),[&](Mesh&m){
                    m.sheet(6,1,[&](float u,float v){
                        float r=mix(x,y,u);
                        return V(r,mix(-6.f,heightAt(r)-.589f,v),0);
                    },.5,1);
                });
                for(int side:{-1,1})b.put(wedge,T(0,0,6.37*side),barrage);
                b.box(V((x+y)*.5,-2.53,0),V(y-x,5.22,12.707),bluestone);
            };
            b.put(under,ident(),barrage.texUV(Q(a.w/8,1,0,0)));
            fill(l,a.x-a.w,i);
            l=a.x+a.w;
            if(i==4)fill(l,85,5);
            for(int side:{-1,1}){
                Mat m=S(1,1,side)*T(0,0,6.37);
                b.put(wall0,m,barrage.texUV(Q(a.w*.21,min(2.f,a.h/4.f),0,.037)));
                for(int q=0;q<3;q++){
                    auto rib=assets.make("vault ring"+k+"_"+str(q),[&](Mesh&m){
                        float r=q==0?-.061:q==1?.174:.976;
                        float size=q==0?.27:q==1?.811:.171;
                        m.sheet(n,2,[&](float u,float v){
                            return arc(u,r+v*size)+Z*(q==1?.274f:.419f);
                        },a.w*.419,1);
                        for(int j=0;j<2;j++)m.sheet(n,1,[&](float u,float v){
                            return arc(u,r+j*size)+Z*(-.194f+v*(q==1?.468f:.613f));
                        },a.w*.486,.761);
                    });
                    b.put(rib,m,q==1?cap:q==0?oxide:bluestone);
                }
                int count=n/2;
                for(int j=0;j<count;j++){
                    v3 c=arc((j+.5f)/count,.16),d=arc((j+.5f)/count,.976);
                    b.beam(point(m,c+Z*.301f),point(m,d+Z*.301f),.0541,.0731,flood);
                    if(lod>=1){
                        b.orb(point(m,mix(c,d,.49)+Z*.318f),.092,oxide,pearl);
                    }
                }
                if(i==2){
                    Mat keystone=m*T(0,a.h+.681,.171);
                    b.box(keystone,O,V(2.673,1.871,.881),cap);
                    b.put(plane,keystone*T(0,0,.463)*S(2.513,1.81,1),Surface(0xe3ab5f,.322,.66,.426).map(Taotie,1,1.11));
                    for(int j:{-1,1})b.orb(point(keystone,V(j*.492,.221,.481)),.094,amber,pearl);
                    if(lod) b.put(ringGeo(.083,42,8),keystone*T(0,-.81,.614)*Rx(PI*.5)*S(.529),patina);
                }
            }
            ++i;
        }
        // Promenade and damp stone coping.
        auto pavers=assets.make("NaiHe walk",[](Mesh&m){
            m.sheet(171,16,[&](float u,float v){
                float x=170*(u-.5);
                return V(x,heightAt(x),(.5-v)*13.79);
            },38,3.1);
            for(int side:{-1,1}){
                m.sheet(172,2,[&](float u,float v){
                    float x=170*(u-.5);
                    return V(x,heightAt(x)-1.054*(1-v),side*6.894);
                },77,.737);
            }
        });
        b.put(pavers,ident(),Surface(0x999995,.263,.14,.064).map(Pavement,.776,1.061));
        for(int k:{-1,1}){
            for(int j=-20;j<=20;j++){
                float x=j*4;
                auto mk=bridgeAt(x,6.588*k)*Rz(tiltAt(x));
                float w=4/cosf(tiltAt(x));
                rails(b,mk,w,lod>=2&&abs(x)<32?2:1,true);
                b.box(mk,V(0,-.13,.271*k),V(w+.086,.269,.475),cap);
                b.box(mk,V(0,-.54,.258*k),V(w+.059,.51,.29),trim(2,.67,.12));
                b.box(mk,V(0,-.836,.339*k),V(w+.064,.128,.61),oxide);
                if(lod>0){
                    b.box(mk,V(0,.006,-6.55*k),V(.028,.007,13.61),flood);
                    b.box(mk,V(0,.009,-.377*k),V(w,.015,.424),trim(1,.361,.094));
                }
                if(j%2==0) {
                    float p=x+2;
                    Mat m=bridgeAt(p,6.591*k);
                    b.add(stoneLantern(lod?1:0),m*S(1.08),1.217);
                    if(lod>=1){
                        b.put(sculpt("lion"),m*T(0,2.134,0)*Ry((k>0?0:PI)+.081)*S(.479),patina);
                        if(abs(x)<42){
                            b.put(post,m*T(0,1.191,.89*k)*S(.041,2.81,.041),lacquer);
                            b.box(m,V(0,2.55,.84*k),V(.163,.114,2.31),ebony);
                            b.add(lampSet(1,0),m*T(0,1.711,1.737*k)*S(1.25),1.173);
                            invocation(b,m*T(0,.917,1.716*k),.456,2.677,4,197+k+j,1,.573);
                        }
                    }
                }
            }
            for(float x:{27.71f,55.33f,74.81f}){
                for(int j:{-1,1}){
                    float h=heightAt(x),size=x>31?1:1.36;
                    Mat m=T(x*j,0,k*6.187);
                    b.put(post,m*T(0,(h-3.62)*.5,0)*S(1.571*size,h+1.748,1.998*size),cap);
                    b.put(post,m*T(0,h-1.746,0)*S(1.874*size,.673,2.281*size),oxide);
                    b.put(post,m*T(0,h-.829,0)*S(1.646*size,1.142,2.129*size),teal);
                    b.put(post,m*T(0,.217,0)*S(2.012*size,.538,2.637*size),bluestone);
                    b.put(post,m*T(0,h-.27,0)*S(1.956*size,.663,2.493*size),barrage);
                    Mat mast=m*T(0,h,k*.394)*S(size);
                    b.put(post,mast*T(0,4.86,0)*S(.132,9.726,.132),lacquer);
                    b.box(mast,V(0,9.357,0),V(2.54,.164,.194),timber);
                    b.put(pin,mast*T(0,9.903,0)*S(.142,1.311,.142),patina);
                    b.put(pearl,mast*T(0,10.597,0)*S(.236),gilt);
                    b.add(lampSet(lod?1:0,0),mast*T(-.681,8.286,0)*S(1.394),1.61);
                    b.add(lampSet(lod?1:0,1),mast*T(.717,8.201,0)*S(1.187),1.18);
                    if(x<35){
                        for(int q:{-1,1}){
                            invocation(b,mast*T(.754*q,7.18,.287*k),.841,6.37,q>0?1:0,913+j*3+q+k*4,lod?1:0,.746);
                        }
                    }
                    if(lod>0)for(int q=0;q<3;q++){
                        b.put(post,mast*T(0,.741+q*4.15,0)*S(.211,.361,.212),scroll(.91,.32));
                    }
                }
            }
        }
        Mat gateway=bridgeAt(0)*Ry(-PI*.5f)*S(.789);
        b.add(pailou(2,lod),gateway,1.146);
        for(int j:{-1,1}){
            invocation(b,gateway*T(j*3.143,4.493,.874),.541,3.694,0,129+j,lod>=1?1:0,.39);
            invocation(b,gateway*T(j*3.149,4.493,-.841),.54,3.617,1,112+j,lod>=1?1:0,.37);
        }
    });
}
void procession(Show&s,float moment,int lod,v3 focus=O,int cutoff=0){
    using namespace folk;
    // Each traveller has a defined lane and offset. All feet progress at lane speed.
    Random r(3165);
    for(int lane=0;lane<4;lane++){
        float z0=(lane-1.5)*2.767f,dx=lane==3?-1.f:1.f;
        int n=lane==1?45:lane==2?38:42;
        float speed=lane==0?.938f:lane==1?.777f:lane==2?.896f:.736f;
        float gap=164.f/n;
        for(int i=0;i<n;i++){
            float center=(i-n*.5)*gap;
            float x=center+r.range(-.626,.626)+speed*dx*moment;
            float theta=r.f()*TAU;
            float z=z0+.156*sin(theta+moment*.51)+r.range(-.177,.177);
            float body=r.range(.908,1.114);
            int role=int((int[]){Traveller,Penitent,Mourner,Traveller,Widow,Drifter,Clerk,Drifter,Penitent,Traveller}[r.rint(10)]);
            bool umb=role==Widow||(role==Drifter&&r.yes(.384)),light=role==Clerk||role==Penitent||r.yes(.427);
            float offset=r.f(),glance=r.range(-.297,.294),angle=r.range(.023,.163);
            int variant=r.rint(933);
            int umbrella=r.yes(.167)?1:0;
            float dist=len(point(bridgeAt(center,z))-focus);
            if(abs(x)>81.75||cutoff&&dist>cutoff)continue;
            int level=lod>=2&&dist<5.7?2:lod&&dist<11?1:0;
            Actor a{role,level,variant};
            a.walk=.781;a.step=offset+moment*speed/(1.24*.781*body);
            a.lean=.023+.172*dx*tiltAt(x);a.yaw=glance+.144*sin(moment*.396+theta);a.nod=angle;
            if(umb)a.umbrella=umbrella;
            if(light){
                a.light=(role==Clerk||role==Widow)?0:1;
                a.casts=dist<6&&lod>=1;
            }
            if(!level&&!lod){
                Mat t=bridgeAt(x,z)*Ry(dx*1.571)*S(body);
                s.b.put(pin,t*T(0,.71,0)*S(.241,1.423,.198),cloth(role,variant));
                s.b.put(pearl,t*T(0,1.501,0)*S(.127,.196,.111),skull);
                if(umb)s.b.add(canopy(umbrella,0),t*T(.036,1.956,.113));
                if(light)s.b.add(lampSet(0,a.light),t*T(-.307,.871,.273)*S(.437),1.861);
            }else walk(s,bridgeAt(x,z)*Ry(dx*PI*.5f+.026*sinf(theta+moment))*S(body),a);
        }
    }
}
void bridgeGlow(Show&s,float power,bool near=false){
    for(int k:{-1,1}){
        for(float x:{-27.71f,0.f,27.71f}){
            s.lamp(V(x,heightAt(x)+3.817,7.437*k),x!=0?0xff4013:0xff8721,(x==0?34.97:111.74)*power,1.039,23);
        }
        if(near){
            for(int i=-1;i<=1;i++)s.lamp(V(i*8-6,heightAt(i*8-6)+1.724,k*6.246),i==1?0xff4c16:0xffb863,6.791*power,.617,8.99);
        }else{
            s.lamp(V(24.291*k,4.31,6.451),0xff5713,72.731*power,1.196,32.437);
            s.lamp(V(13.97*k,.413,-2.314),0x31b7fb,54.127*power,1.271,31);
        }
    }
}
}
