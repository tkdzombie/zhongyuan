#pragma once
#include "houseplants.h"
#include "hearth.h"
#include "city.h"
namespace home {
constexpr float glassZ=-1.634,sideL=-.794,sideR=1.634,pane=.607;
const Surface chipped=Surface(0x699488,.39,.11).map(Flake,.657,.583,.47,1.46);
const Surface trim=Surface(0xe3d5ad,.43,.059).map(Flake,.342,.478,1.31,.29);
const Surface para=Surface(0x344b50,.336,.34).map(Flake,.54,.592);
void sliding(Batch&b,int j,Mat world=ident()){
    float x=sideL+(j+.5)*pane;
    auto root=world*T(x,1.434,glassZ+.036*(j%2));
    auto edge=bevelBox(.044,3);
    for(int k:{-1,1}){
        b.put(edge,root*T(.2861*k,0,0)*S(.034,1.104,.031),chipped);
        b.put(edge,root*T(.2671*k,0,.001)*S(.005,1.039,.019),brown);
        b.put(edge,root*T(0,.535*k,0)*S(.594,.034,.031),chipped.texUV(Q(1,.1,.612,.17)));
        b.put(edge,root*T(0,.516*k,.003)*S(.541,.005,.021),brown);
    }
    if(j%2){
        auto latch=root*T(.284,.053,.031);
        b.put(edge,latch*S(.031,.076,.021),cast);
        b.put(roundPost,latch*Rx(PI*.5)*S(.011,.044,.011),gilt);
        b.put(edge,latch*T(-.031,.013,.029)*Rz(-.413)*S(.083,.013,.017),gilt);
        for(int k:{-1,1})b.put(post,latch*T(0,.03*k,.013)*Rx(PI*.5)*S(.0021,.003,.0021),iron);
    }
}
const Batch& shell(int lod){
    return cached("old riverside flat"+str(lod),[&](Batch&b){
        auto edge=bevelBox(.041,2);
        // Living room. Lofty window and transom. Right-hand casement slides open.
        b.box(V(0,-.069,.606),V(4.56,.134,4.711),Surface(0x986c48,.334,.03).map(Plank,.816,.674,2,2));
        b.box(V(0,2.767,.606),V(4.61,.155,4.711),wall);
        for(int k:{-1,1}){
            b.box(V(k*2.23,1.37,.606),V(.17,2.747,4.693),wall);
            b.box(V(k*2.14,.529,.606),V(.021,1.061,4.617),sea.map(Plaster,.741,.774,2,.55));
            b.box(V(k*2.121,1.071,.606),V(.021,.026,4.61),bottle);
            b.box(V(k*2.119,.049,.606),V(.027,.103,4.619),brown);
            b.box(V(k*2.121,2.647,.606),V(.059,.087,4.61),trim);
        }
        b.box(V(-.67,1.371,2.903),V(3.087,2.741,.141),wall);
        b.box(V(2,1.371,2.901),V(.486,2.74,.137),wall);
        b.box(V(1.374,2.364,2.89),V(1.086,.631,.154),wall);
        for(int j:{0,1}){
            float x=j?1.784:.827;
            b.put(edge,T(x,1.04,2.812)*S(.096,2.087,.117),oldPine);
        }
        b.put(edge,T(1.313,2.041,2.814)*S(1.073,.103,.117),oldPine);
        b.box(V(-.643,.513,2.81),V(2.903,1.024,.039),sea);
        b.box(V(-.643,1.039,2.787),V(2.913,.027,.031),bottle);
        // Warm hallway behind a half-open door
        b.box(V(1.25,1.215,4.28),V(6.6,2.631,.141),sea);
        b.box(V(1.25,-.058,3.61),V(6.6,.111,1.712),brown);
        auto door=T(1.756,0,2.833)*Ry(1.024);
        b.put(edge,door*T(-.431,1.019,0)*S(.856,2.04,.048),darkPine);
        for(int j=0;j<3;j++)b.put(edge,door*T(-.431,.367+j*.638,-.023)*S(.697,.549,.023),oldPine);
        b.put(ball,door*T(-.789,.97,-.057)*S(.036),gilt);
        for(int j:{0,1}){
            float x=j?(sideR+2.141)*.5:(sideL-2.141)*.5;
            float width=j?2.141-sideR:2.141+sideL;
            b.box(V(x,1.351,-1.692),V(width,2.71,.169),wall);
            b.box(V(x,.53,-1.601),V(width,1.06,.023),sea);
            b.box(V(x,1.071,-1.574),V(width,.031,.024),bottle);
        }
        b.box(V(.42,.431,-1.691),V(2.44,.86,.17),sea.map(Plaster,.673,.71,1.51,.51));
        b.box(V(.42,2.553,-1.692),V(2.44,.332,.169),wall);
        b.box(V(0,.047,-1.59),V(4.283,.094,.031),brown);
        b.box(V(0,2.65,-1.599),V(4.337,.079,.07),trim);
        b.put(edge,T(.42,.861,-1.629)*S(2.59,.041,.41),Surface(0xecd7b3,.341,.126).map(Marble,.54,.171,1,.35));
        for(int j=0;j<4;j++){
            if(j!=1)sliding(b,j);
            v3 ctr=V(sideL+(j+.5)*pane,2.184,glassZ);
            for(int k:{-1,1}){
                b.put(edge,T(ctr)*T(.29*k,0,0)*S(.038,.397,.047),chipped);
                b.put(edge,T(ctr)*T(0,.178*k,0)*S(.61,.041,.051),chipped);
            }
        }
        for(float h:{.881f,1.982f,2.378f})b.put(edge,T(.421,h,glassZ+.017)*S(2.477,.038,.096),trim);
        for(float x:{sideL,sideR})b.put(edge,T(x,1.637,glassZ+.017)*S(.046,1.49,.094),trim);
        for(float offset:{-.018f,.014f,.048f})b.box(V(.411,.906,glassZ+offset),V(2.431,.019,.006),steel);
        // Greying conduit, ceramic junctions, pull switch
        for(float x:{-1.932f,-1.944f})b.rod(V(x,1.341,-1.574),V(x,2.631,-1.574),.0049,trim);
        for(int j=0;j<4;j++)b.put(cylinder,T(-1.937,1.49+j*.344,-1.574)*Rx(1.571)*S(.027,.043,.027),ivory);
        b.put(edge,T(-1.937,1.311,-1.561)*S(.094,.104,.046),ivory);
        b.put(edge,T(-1.937,1.311,-1.528)*Rx(.21)*S(.051,.063,.036),coal);
        b.add(almanac(),T(-1.198,1.596,-1.583)*Rz(.027)*S(1.146));
        b.add(cabinet(),T(-1.481,0,-1.319));
        b.add(cupboard(),T(1.923,0,.068)*Ry(-1.571));
        b.add(thermos(),T(-1.762,.786,-1.217)*Ry(.281)*S(1.26));
        b.add(cabinet(),T(-1.391,0,2.526));
        b.add(thermos(),T(-1.271,.786,2.461)*Ry(2.716));
        // Traditional stack of bamboo winnowing trays
        for(int j=0;j<3;j++){
            v3 p=V(-2.089,1.383+.394*(j%2),-.376+.397*j);
            auto m=T(p)*Ry(1.571)*Rx(1.571)*S(1+j*.133);
            b.put(cylinder,m*S(.154,.011,.154),maple.map(Fabric,.73,.813,3,3));
            b.put(ringGeo(.073,72,9),m*S(.154),maple);
            for(int i=0;i<8;i++)b.put(ringGeo(.007,72,5),m*T(0,.006,0)*S(.069+.011*i),oldPine);
        }
        leaves(b,T(1.271,.88,-1.566),851,lod);
        jasmine(b,T(-.566,.884,-1.52),133,lod);
        jasmine(b,T(-1.671,.784,2.507)*S(1.3),412,lod);
        peppers(b,T(1.923,2.319,-1.516));
        // Curtain rod with brass ball finials
        b.rod(V(-1.036,2.481,-1.317),V(1.811,2.481,-1.317),.013,brown,roundPost);
        for(int j:{-1,1})b.orb(V(.39+1.427*j,2.481,-1.317),.027,gilt);
    });
}
void drapes(Batch&b,Mat m,int side){
    float x=.416+1.254*side;
    Mat f=m*T(x,2.44,-1.341)*S(-side,1,1);
    auto g=assets.make("curtain gathered",[](Mesh&m){
        m.sheet(157,85,[](float u,float v){
            float q=1-v;
            float phase=(u+.009*cos(q*7.4+4*u))*TAU*6.5;
            float y=-q*(1.781-.016*cos(phase));
            float width=.57-.237*expf(-sq((q-.634)/.291))-.33*expf(-sq((q-.64)/.173));
            width=.643-.418*expf(-sq((q-.64)/.268));
            float bend=.116*sin(PI*q*1.6)-.031*q;
            float z=.041*sin(phase)+.021*sin(3.126*phase)+.08*sq(q)*sin(2.8*u)+.026*sin(q*12+u*7);
            return V((u-.248)*width+bend-.071,y,z);
        });
    });
    auto swatch=Surface(0x6e9896,.71,.071).map(Damask,.491,.771,2,4).shape(Foliage).move(13,side*.171);
    b.put(g,f,swatch);
    for(int i=0;i<9;i++){
        auto a=f*T((i-3.3)*.068,.041,.023);
        b.put(ringGeo(.091,29,5),a*Rz(1.571)*S(.021),gilt);
        b.put(ball,a*T(0,-.028,0)*S(.008,.02,.008),brass);
    }
    for(int j=0;j<3;j++)b.put(ringGeo(.041,53,7),f*T(-.026,-1.128+.0111*j,.024)*Rz(-.127)*S(.129,.116,.089),gilt);
    b.put(post,f*T(-.117,-1.209,.069)*S(.012,.113,.011),gilt);
    for(int k=0;k<13;k++)b.put(pin,f*T(-.117,-1.293,.069)*Ry(k*2.418)*Rz(.097)*T(.009,0,0)*S(.0029,.134,.0029),oldRed);
}
void flat(Show&s,Mat room,int lod=1,float opened=0,float dawn=0,bool lamps=true,bool ceilingOn=true){
    s.b.add(shell(lod),room);
    drapes(s.b,room,-1);drapes(s.b,room,1);
    sliding(s.b,1,room*T(-.607*opened,0,0));
    fan(s,room*T(-1.34,.782,-1.251)*Ry(.43)*S(.94),dawn>.78?0:s.t*.317);
    s.b.add(tableLamp(),room*T(-.665,.749,.358),lamps?1:.036);
    ceiling(s.b,room*T(-.19,2.071,.163),ceilingOn?1:.061);
}
}
