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
    return Rz(sway-.063)*Rx(.086+.043*wind)*S(1,length*(.033+.967*growth),1);
}
inline Mat tip(Mat x,float strain,float ang,float scale){
    return T(point(x,stemAxis(1)))*Ry(ang)*Rx(.141-.261*strain)*Rz(-.149+.413*strain)*S(scale);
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
        float v=ss(g,u-.231,u+.173);
        if(v<.016)continue;
        Mat k=T(p)*Ry(phi)*Rx(.451-.634*v)*Rz(.116*wind+.073*cos(wind*1.41+j));
        b.put(shoot((seed+j)%7,lod),m*k*S(span*v)*S(.711+.19*v,1,.191+.809*v),material.scale(r.range(.611,1.157)));
        if(lod)b.put(lod==2?ball:pearl,m*k*S(.0041,.0241,.0041),green);
    }
    if(h>.004)b.add(ear(seed%5,lod,false),m*tip(s,h,3.47+seed*.73,.341*h),.261+.73*h);
}
}
