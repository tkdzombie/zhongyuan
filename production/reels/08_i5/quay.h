#pragma once
#include "souls.h"
#include "rivercrossing.h"
namespace quay {
using namespace city;
const Surface stepRock=Surface(0x787d73,.221,.203).map(Pavement,.88,.793,3.7,.66);
const Surface rampRock=Surface(0x675d54,.31,.181).map(Slate,.86,.761,2,4);
const Surface waterStone=Surface(0x6c747b,.207,.291).map(Basalt,.513,.828,1,3);
const Surface enamel=Surface(0x476064,.213,.462).map(Rust,.436,.737,2,2);
const Surface rope=Surface(0xb9895c,.62,.103).map(Ashwood,.634,1.004,7,1);
const Surface rind=Surface(0x917349,.271,.542).map(Rust,.376,.825,2,3);
const Surface warning=Surface(0xffaa27,.283,.331,.079).map(Concrete,.37,.64,1,2);
const Surface bead=Surface(0x748589,.107,.643,.034).map(Flake,.14,.264).shape(Plume);
const Surface bulb=fire(0xffb761,5.13);
const Surface dead=Surface(0x3b352d,.347,.193).map(Oak,.77,.96,1.32,2.23);
inline Mat origin(){return T(-196.94,0,126.5)*Ry(PI*.5);}
inline v3 world(float x,float y,float z){return point(origin(),V(x,y,z));}
inline v3 world(v3 p){return point(origin(),p);}
inline float lowY(){return .118f;}
inline float height(int i){return lowY()+i*.163;}
// Positive depth measured back toward the bank.
inline float depth(int i){
    return i>0?2.461f+.341f*(i-1)+1.13f*(i>9)+1.41f*(i>22)+1.17f*(i>34):0;
}
inline float land(int i){return -.5f*(depth(i+1)+depth(i));}
inline Mat postAt(int sign,int lvl){
    return T(sign*8.531,height(lvl),land(lvl))*Ry(-sign*PI*.5);
}
inline const Batch& lightPole(int lod){
    return cached("river street lamp."+str(lod),[&](Batch&b){
        auto q=lathe("lamp base"+str(lod),{U(.316,-.13),U(.331,.094),U(.288,.193),U(.241,.226),U(.216,.24),U(.214,.971),U(.269,1.03),U(.261,1.081),U(.167,1.143),U(.149,1.282),U(.097,1.361),U(.071,4.61),U(.096,4.66),U(.079,4.73),U(.079,5.14),U(.019,5.27)},lod?36:12,true,2);
        b.put(q,ident(),enamel);
        for(float y:{.211f,1.041f,1.263f,4.721f,5.067f})b.put(ringGeo(.084,lod?36:17,5),T(0,y,0)*S(y<1.071?.269:y<1.34?.191:.092),rind);
        b.put(ball,T(0,5.169,0)*S(.138,.241,.138),rind);
        for(int k:{-1,1}){
            auto a=Ry(k==1?0:PI);
            b.box(a,V(0,4.882,.481),V(.097,.081,1.04),enamel);
            auto curve=assets.make("lampscroll",[](Mesh&m){tube(m,23,8,[](float u){
                return V(0,4.344+.49*sin(1.571*u),.063+.89*u);
            },.041);});
            b.put(curve,a,rind);
            b.rod(point(a,V(0,4.584,.914)),point(a,V(0,4.89,.914)),.036,rind);
            Mat m=a*T(0,4.366,.914);
            b.put(roundPost,m*S(.186,.511,.186),bulb);
            b.put(ball,m*T(0,.336,0)*S(.137),rind);
            b.put(roundPost,m*T(0,.264,0)*S(.24,.056,.24),enamel);
            b.put(roundPost,m*T(0,-.264,0)*S(.204,.047,.204),rind);
            for(int i=0;i<7;i++)b.put(pin,m*Ry(i*TAU/7)*T(0,0,.187)*S(.011,.534,.011),enamel);
        }
    });
}
const Batch& capstan(int lod){
    return cached("capstan"+str(lod),[&](Batch&b){
        auto bollard=lathe("bollard"+str(lod),{U(.279,0),U(.282,.104),U(.273,.126),U(.211,.151),U(.157,.179),U(.158,.524),U(.247,.537),U(.249,.601),U(.182,.627)},lod?46:18,true,2);
        b.put(bollard,ident(),brake::cast);
        b.put(post,T(0,.451,0)*S(.161,.084,.161),warning);
        for(int j=0;j<8;j++)b.put(pin,Ry(j*PI*.25)*T(.218,.137,0)*S(.029,.086,.029),enamel);
        auto wind=assets.make("coiled rope",[](Mesh&m){
            tube(m,107,7,[](float q){return circle(4.91*TAU*q,.137*q+.197,.18+.007*sin(17.31*q));},.018);
        });
        b.put(wind,ident(),rope);
    });
}
const Batch& terrace(int lod){
    return cached("river landings"+str(lod),[&](Batch&b){
        Random r(23287);
        auto g=lod?bevelBox(.021,3):cube;
        b.box(V(0,-2.65,-10.31),V(52,3.74,21.77),rampRock);
        for(int k:{-1,1}){
            b.box(V(22.371*k,2.741,-11.41),V(9.33,9.121,19.807),rampRock);
            b.box(V(22.371*k,7.281,-11.41),V(9.43,.245,19.98),waterStone);
            for(int j=-3;j<=3;j++)b.box(V(22.371*k+1.46*j,3.196,-1.517),V(.451,8.176,.531),waterStone);
            du::rails(b,T(22.371*k,7.33,-1.981),8.8,lod,true);
            for(int j=0;j<2;j++){
                int l=j?1:0;
                b.add(town::planeTree((j+k+3)%3,false),T(21.641*k,7.41,-4.331-8.167*j)*Ry(k+j)*S(1.742));
                b.box(V(21.641*k,7.874,-4.331-8.167*j),V(5.648,.94,6.103),rampRock);
            }
        }
        for(int j=0;j<45;j++){
            float h=height(j),d=depth(j+1)-depth(j),z=land(j);
            b.box(V(0,(h-1.576)*.5,z),V(37,1.512+h,d+.009),rampRock);
            float x=-18.511;
            int ns=0;
            while(x<18.514){
                float w=min(18.551f-x,r.range(.916,2.614));
                if(w<.017)break;
                float m=x+w*.5f;
                auto surf=stepRock.scale(r.range(.667,1.391));
                b.put(lod&&j<=2?g:cube,T(m,h-.093+r.range(-.004,.004),z)*S(w-.009,.186,d-.006),surf);
                b.box(V(m,h-.017,-depth(j)+.003),V(w-.017,.026,.014),enamel);
                if((ns+j*2)%7==0&&j>0)b.box(V(m,h-.084,-depth(j)+.009),V(.443,.037,.023),fire(0xffbd7c,1.163));
                if(j==0&&lod)for(int i=0;i<4;i++)b.put(roundPost,T(m+w*(i-1.5)*.19,h+.001,-.091)*S(.021,.006,.021),rind);
                x+=w;ns++;
            }
            if(j==0||j==9||j==22||j==34)for(int k:{-1,1})b.add(lightPole(lod),postAt(k,j));
        }
        for(int j=0;j<4;j++){
            float x=4.339+j*3.796;
            for(int k:{-1,1})b.add(capstan(lod),T(k*x,lowY(),-.376));
        }
        for(int k:{-1,1}){
            for(float x:{4.03f,12.83f,17.79f}){
                for(int i=1;i<=43;i++){
                    auto a=V(k*x,height(i)+.996,land(i)),d=V(k*x,height(i+1)+.996,land(i+1));
                    if(i%3==1||i==43){
                        b.rod(a-Y*1.12f,a,.041,steel,post);
                        b.put(post,T(a-Y*.936f)*S(.096,.172,.096),enamel);
                        b.put(post,T(a-Y*.127f)*S(.046,.054,.046),warning);
                    }
                    for(float y:{0.f,-.491f}){
                        b.rod(a+Y*y,d+Y*y,y==0?.039:.021,steel,post);
                        if(y==0)b.rod(a-Y*.031f,d-Y*.031f,.019,fire(0xff731a,1.117),pin);
                    }
                }
            }
            if(lod)for(int i=0;i<3;i++){
                auto c=V(k*(4.339+i*3.796),.394,-.37);
                auto d=c+X*k*3.796;
                auto g=assets.make("dockrope"+str(i),[&](Mesh&m){
                    tube(m,61,8,[&](float u){return V(3.796*u,.296*sin(PI*u),-u*u*.041);},.028);
                });
                b.put(g,T(c)*S(k,-1,1),rope);
            }
        }
        // Wet leaves and paper fragments collect against the last two steps.
        for(int i=0;i<(lod?167:39);i++){
            float x=r.range(-16.61,16.61),z=r.range(-2.61,0);
            auto p=V(x,lowY()+.004+r.f()*.009,z);
            b.put(pearl,T(p)*Ry(i*2.67)*S(.016,.004,.051),i%3?dead:brass);
        }
    });
}
}
