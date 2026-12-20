#pragma once
#include "vestments.h"
namespace earth {
// Flying stoles. A double layer of vermilion and cinnabar climbs from each elbow
// in a different plane. The fragment shader follows the metallic warp on the edges.
inline v3 trail(int j,float u,float v){
    static const vector<v3> top={V(.91,-1.067,-.081),V(1.693,-1.337,.036),V(2.371,-1.104,.357),V(2.735,-.531,.734),V(2.879,.143,.471),V(3.447,.89,-.144),V(4.538,.987,-.707),V(5.367,.393,-.674),V(5.971,.296,-.1),V(7.17,.68,.611)};
    static const vector<v3> second={V(.984,-1.341,.191),V(1.746,-1.771,.297),V(2.237,-2.063,.384),V(3.316,-1.957,.467),V(4.221,-1.197,.029),V(5.143,-.716,.343),V(5.911,-.573,1.116),V(6.333,-.243,1.741),V(7.111,-.329,2.316)};
    static const vector<v3> low={V(1.014,-2.361,1.344),V(1.869,-2.797,.976),V(2.339,-3.044,.214),V(3.065,-3.441,-.33),V(4.233,-3.317,.24),V(5.091,-2.876,1.377),V(6.167,-2.919,2.011),V(7.01,-3.921,1.717),V(8.741,-4.323,.846),V(9.37,-3.737,.831)};
    auto&curve=(j%3==0?top:j%3==1?second:low);
    auto center=spline(curve,u);
    if(j>=3)center+=V(.063,-.159,.183)+V(.131,.457,-.602)*sinf(u*9.177);
    auto normal=norm(spline(curve,u+.007)-spline(curve,u-.007));
    auto side=norm(cross(Z,normal));
    float twist=.611*cosf(u*9.71+j*.71)+u*10.3-j*.83f;
    v3 across=norm(dir(axis(normal,twist),side));
    float width=(j==0?.437:j==2?.559:j>=3?.087:.233)*(.841+.21*sinf(5.6*u+.3));
    float undulate=.061f*sinf(v*9+u*27)*sinf(PI*v);
    return center+width*((v-.5)*across+undulate*norm(cross(normal,across)));
}
inline void scarves(Batch& b,Mat m,int lod,float t,float wind){
    for(int k:{-1,1}){
        Mat side=m*S(k,1,1);
        for(int j=0;j<6;j++){
            if(lod==0&&j>3)continue;
            auto cloth=assets.make("pei"+str(j)+".lod"+str(lod),[&](Mesh&g){
                g.sheet(lod==2?212:lod?114:57,j>=3?5:lod?16:7,[&](float u,float v){return trail(j,u,v);});
            });
            auto s=Surface(j%3==2?0xd45729:j>=3?0xffc167:0xd62a15,.576,.063,.092).map(Damask,.711,.846).shape(FabricGold,Q(wind,t,0,0)).move(20,.936*j+.514*k);
            b.put(cloth,side,s);
        }
        auto pin=side*T(1.347,-.97,.496)*Ry(.43)*Rz(-.371);
        blossom(b,pin,.229,9,chased,blue,lod==2?1:0,true);
        for(int i=0;i<4;i++){
            Mat m=pin*T(.186,-.146*i,-.076*i)*Rz(-1.912-.374*i);
            petal(b,m,.143,.571-.036*i,i%2?chased:kingfisher,0,lod?1:0);
        }
        for(int i=0;i<3;i++){
            float phase=t*1.74+k+.72*i;
            Mat c=pin*T(.187+.046*i,-.053,.067)*Rz(.433-.163*i+.04*sin(phase)+wind*.187)*Rx(-.361);
            pearls(b,c,.631+.146*i,.023,13+2*i,28+i,lod,phase,.17);
        }
        auto hair=assets.make("flowing locks.2"+str(lod),[&](Mesh&g){
            int n=lod?15:8;
            for(int j=0;j<n;j++){
                float r=(j+.5)/n;
                vector<v3> p={V(.461,.237,-.231),V(.421,-.213,-.613),V(.36,-.641,-.716),V(.441+.61*r,-1.124,-.671),V(.894+r*.643,-1.546,-.754),V(1.189+.847*r,-2.158,-.829),V(1.813+.437*r,-2.914,-1.311)};
                sweep(g,lod?71:24,7,[&](float u){return spline(p,u)+.027f*V(sin(r*12+u*18),0,cos(u*21-r*14));},[&](float u){return .004+.119*sq(1-u);});
            }
        });
        b.put(hair,side,charcoal);
    }
}
const Batch& mandorla(int lod,int layer){
    return cached("boshan"+str(lod)+str(layer),[&](Batch&b){
        auto ring=[&](float size,float thick,float z,Surface s){
            b.put(ringGeo(thick/size,lod==2?286:174,lod==2?9:6),T(0,0,z)*Rx(PI*.5)*S(size),s);
        };
        auto light=fire(0xffba42,4.617);
        if(layer==0){
            ring(2.129,.017,.184,light);
            ring(2.246,.024,.149,chased);
            ring(2.371,.065,.131,old);
            ring(2.414,.021,.229,thread);
            ring(2.53,.017,.071,light);
            ring(2.603,.022,.067,chased);
            for(int k=0;k<48;k++){
                auto m=Rz(k*TAU/48)*T(0,2.399,.237);
                if(k%4==0){
                    blossom(b,m,.201,8,chased,k%8?pomegranate:blue,lod==0?0:1,false);
                    auto h=m*T(0,.174,-.123)*Rx(-.121);
                    petal(b,h,.427,.767,old,0,lod?1:0);
                }else{
                    curl(b,m*Rz(.73),.153,thread,k%2,lod?1:0);
                    jewel(b,m*T(.147,0,.023),.049,.081,bamboo,lod==2?1:0);
                }
            }
        }
        if(layer==1){
            ring(2.743,.014,-.073,thread);
            ring(3.451,.021,.017,light);
            ring(3.531,.037,.037,chased);
            ring(3.668,.007,.029,light);
            for(int j=0;j<84;j++){
                Mat h=Rz(j*TAU/84)*T(0,2.663,0);
                float len=.617+.233*(j%3==0);
                petal(b,h*Rx(-.146),.21,len,j%2?chased:old,0,lod==2?1:0);
                Mat p=h*T(0,.961,0);
                if(j%7==0)rosette(b,p,.237,0);
                if(j%3==0)b.put(paddy(1),h*T(0,.779,.027)*S(.21,.219,.211),light);
                b.put(post,h*T(.057,.383,-.067)*S(.007,.727,.007),thread);
            }
        }
        if(layer==2){
            ring(3.891,.014,-.131,thread);
            Random r(179);
            for(int j=0;j<397;j++){
                float a=j*TAU/397;
                float L=r.range(.127,2.931)*r.range(.43,1.19);
                Mat h=Rz(a)*T(0,3.731,-.133);
                b.put(pin,h*T(0,L*.5,0)*S(.0027,L,.0027),fire(j%2?0xffc65b:0xff8914,r.range(.713,2.761)));
                b.put(pearl,h*T(0,L+.06,0)*S(r.range(.008,.027)),j%3?chased:light);
            }
        }
    });
}
inline void halo(Batch&b,Mat root,int lod,float t,float power,float come=1){
    Mat center=root*T(0,.036,-2.417)*Rx(-.013);
    for(int j=0;j<3;j++){
        float v=ss(come,.041+j*.113,.68+j*.133);
        if(v<.005)continue;
        Mat motion=center*Rz((1-v)*(j==1?-.44:.664)+t*(j==1?-.0172:.0377))*S(.691+.309*v);
        b.add(mandorla(lod,j),motion,power*(.143+.86*v),.37+.63*v);
    }
}
inline void dawnLight(Show&s,float ev,float haze,float t,float boost){
    daylight(s,ev,haze);
    s.w.dome=Q(.131,.183,.237,0);
    s.w.soil=Q(.153,.083,.063,0);
    s.w.env.w=.546;s.w.grade=Q(1.011,.995,.987,1.041);
    s.w.haze=Q(.427,.213,.114,.016*haze);
    s.w.sun=vec4(norm(V(.627,.287,-.746)),.028);
    s.w.key.xyz=V(4.7,2.47,1.14);
    s.w.sky.w=.21;
    s.w.zenith=Q(.066,.156,.164,0);
    studio(s,.776);
    s.lamp(V(-3.417,1.719,3.633),0xffbe7d,8.67,.924,11.17);
    s.lamp(V(1.37,-1.061,3.841),0x76c2ee,1.137,.417,6.67);
    s.lamp(V(0,.13,-1.36),0xff891f,6.67*boost,.76,6.27);
    s.lamp(V(1.447,.753,1.89),0x96d2ff,.331,.143,5.71);
    s.lamp(V(1.68,-2.046,1.127),0xff8533,1.87,.314,5.77);
    s.lamp(V(-1.873,-1.391,.679),0xffad4f,1.636,.413,5.413);
    s.w.custom[4]=Q(1.914,.241,0,.017);
    s.w.bloom=Q(.239,.097,.251,.123);
}
}

namespace earth {
inline void aureole(Show&s,Mat body,float time,float energy){
    s.w.custom[25]=vec4(point(body,V(0,.036,-2.417)),3.151*len(dir(body,Y)));
    s.w.custom[26]=vec4(V(1.77,.617,.124)*energy,time*.039f);
}
inline void horizon(Show&s,float warmth){
    s.w.env=Q(Harvest,-.364,1.914,.561);
    s.w.sky=Q(.421,.719,warmth,.17);
    s.w.horizon=Q(.111,.209,.257,0);
    s.w.zenith=Q(.006,.029,.054,0);
    s.w.haze=Q(.147,.134,.112,.00341);
    s.w.custom[2]=Q(.913,0,0,0);
    s.w.fog=Q(.007,2.74,.166,-3.3);
    s.w.wind.w=41;
    s.w.grade=Q(.979,1.014,1.073,1.017);
    s.w.bloom=Q(.229,.091,.25,.092);
    du::cloudBank(s,.557,-4.574,.817,V(.361,.249,.146),.741);
}
}
