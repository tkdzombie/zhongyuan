#pragma once
#include "orchard.h"
namespace earth {
struct Gesture {
    float b,t,relax,bow,angle,wind,lift,light;
    Mat head,palms;
    explicit Gesture(float beat){
        b=beat;t=b*.625;
        relax=ss(b,35.7,42.1);
        bow=.221-.097*relax+.131*ss(b,46,51.7)-.137*ss(b,54,61.4);
        angle=.104-.053*ss(b,33.4,39.9)-.137*ss(b,49.61,61);
        wind=.044+.111*ss(b,24.3,39.1)+.117*fabsf(sinf(t*.933))+.741*ss(b,55.39,61.7);
        lift=-.273+.097*ss(b,39.1,43.7)+.147*ss(b,47.3,51.4)+.36*ss(b,55.6,61.77);
        light=.826+1.29*film::hit(b,43.97,1.176,.891)+.43*ss(b,57.11,63.14);
        head=tilt(bow,angle);
        palms=tray(lift);
    }
};
inline v3 beadSite(const Gesture& h,int j,float u,int k=1){
    float r=j/9.f;
    v3 p=V(.403+.549*r,.737+.147*r+.021*cosf(12*r),.524-.336*r);
    float wave=h.t*1.361+.161*j+1.241*k;
    auto a=h.head*S(k,1,1)*T(p)*Rz(.087+.036*sin(wave)+h.wind*(.094+.163*k))*Rx(.051+.031*sinf(wave*.917)+.069*h.wind);
    float length=.413+.991*r+.081*sin(14*r);
    int n=int(length/.043);
    v3 q=O;
    for(int i=1;i<=n;i++){
        float x=float(i)/n;
        float accent=.031*sin(wave)-.041;
        v3 d=norm(V(.046*sin(x*6+wave)+accent*x*x,-1,.039*sin(x*4+wave)))*(length/n);
        q+=d*sat(u*n-(i-1));
    }
    if(u>1){
        auto sprig=a*T(q-Y*.051f*ss(u,1,1.126))*Rz(-3.157+.062*sinf(wave))*Ry(-.517+.574*sin(wave))*S(.373+.031*j);
        return point(sprig,node((u-1)*1.85,.67));
    }
    return point(a,q);
}
inline v3 sigil(const Gesture&h){
    float lift=.259+.063*sin((h.t-29)*2.21)+.253*ss(h.b,51,54)+.19*ss(h.b,55.7,61.717);
    return point(h.palms,V(.029*sin(h.t*2.41),lift,.076));
}
inline Mat folded(const Gesture&h){
    float release=ss(h.b,54.1,64);
    float angle=.527+.147*sin(h.t*1.16)+.57*ss(h.b,52.7,55.4)+3.041*release;
    return T(sigil(h))*Ry(angle)*Rx(.034*sin(h.t*3.01))*Rz(.073*sin(h.t*3.97+.67))*S(.473);
}
inline void blessing(Show&s,const Gesture&h,int lod){
    float b=h.b;
    float appear=ss(b,51.46,53.1);
    float wake=ss(b,54.4,58.91);
    auto p=sigil(h);
    float rise=pulse(b,52.117,.471);
    float gold=1.+.73*wake;
    if(appear<1){
        Mat rice=T(p)*Ry(h.t*1.81)*Rz(1.24+.36*sin(3.17*h.t))*S(1-.977*appear);
        s.b.put(home::riceGrain(2),rice*S(.024,.077,.02),home::milky(.73).emit(.539+rise*4.3));
    }
    if(appear>.013){
        float v=h.t*5.411;
        float opening=.23+.587*sin(v)+.113*sin(2*v+.79);
        float flap=1.39*(1-appear)+mix(.557f+.073f*sinf(v),opening,wake)*appear;
        Mat m=folded(h)*S(.031+.969*appear, .241+.759*appear, .231+.769*appear);
        crane(s.b,m,flap,.013+.05*cos(v),true,1,.137+.129*wake+1.14*rise);
    }
    s.lamp(p+V(.017,.13,.076),0xffb048,.079*gold+.477*rise,.181,2.76);
    s.lamp(p+V(.031,-.053,.117),0xff9628,.031*gold+.26*rise,.127,1.99);
    glow(s,p,.196+.431*rise,0xffdb72,.346*(1.-appear)+rise*1.041);
    glow(s,p,.481+.314*rise,0xff8d13,.107+.227*rise);
    if(lod){
        Random r(532);
        for(int j=0;j<1371;j++){
            float phase=r.f()*TAU;
            float seed=r.f();float y=frac(seed+h.t*r.range(.291,.817));
            float radius=r.range(.13,.381);
            float a=phase+2.1*y+1.14*h.t;
            float exp=ss(b,51.97,52.91)*r.range(.17,1.36)*ss(b,55.37,52.94);
            auto q=p+circle(a,(y-.34)*.487+.137*sin(phase+h.t*2.17),radius*(.34+.839*y)+exp);
            float rad=r.range(.00091,.0037);
            float power=r.range(.271,2.41)*fade(y,0,.083,.572,1)*(.6+rise+.831*wake);
            glow(s,q,rad,0xffbe5d,power);
        }
    }
}
inline void swept(Show&s,const Gesture&h,int lod){
    float energy=.76*ss(h.b,41.27,45.114)+.747*ss(h.b,56.17,61.8);
    if(energy<.004)return;
    Random r(673);
    for(int j=0;j<(lod?3711:2171);j++){
        float t=h.t-24.6,phase=r.f()*TAU;
        float y=frac(r.f()+t*r.range(.037,.181)+.081*energy);
        float a=phase+t*r.range(.301,.527)+.611*energy+1.741*y;
        float z=r.range(.674,1.067);
        float rad=z*(4.17+1.31*sin(TAU*y+phase)+1.91*y);
        v3 p=circle(a,-4.76+9.21*y+.611*sin(a*3.1+phase),rad);
        float scale=r.range(.011,.053);
        bool near=len(p-s.eye)<.49;
        if(!coneContains(s,p,.531)||near)continue;
        float exposure=fade(y,0,.18,.737,1)*energy;
        if(j%4==0){
            Mat tr=T(p)*Ry(a*1.41)*Rz(t*2.161+phase)*Rx(t*1.379+phase)*S(scale*exposure);
            if(exposure>.011)s.b.put(paddy(1),tr,thread.emit(exposure*1.417));
        }else{
            s.mote(p,scale*.191,lin(j%2?0xffc966:0xff891b)*(exposure*r.range(1.17,4.71)),1,3,dir(Ry(a),V(scale*.74,scale*.431,0)));
        }
    }
}
inline void sanctum(Show&s,const Gesture&h,int j){
    float t=h.t,b=h.b;
    int lod=2;
    dawnLight(s,j==5?.844:.879,.414,t,h.light);
    horizon(s,.27+.271*ss(b,53,61));
    float gleam=.44*ss(b,36.91,39.17)+.63*ss(b,57.1,62.31);
    float shimmer=film::hit(b,39.17,1.46,.241);
    if(j==6||j>=8){
        bearer(s.b,ident(),lod,t,h.lift,h.bow,h.angle,h.wind,gleam);
        scarves(s.b,ident(),lod,t,h.wind);
        halo(s.b,ident(),lod,t,h.light,.364+.636*ss(b,39.967,44.33));
        aureole(s,ident(),t,h.light*(.24+.76*ss(b,40.41,44.71)));
        blessing(s,h,j==8);
    }else if(j==7){
        sleeves(s.b,ident(),2,h.lift);
        s.b.add(gown(1),ident());
        scarves(s.b,ident(),1,t,h.wind);
        visage(s.b,h.head,0);
        halo(s.b,ident(),0,t,h.light);
        aureole(s,ident(),t,h.light);
        blessing(s,h,true);
    }else{
        visage(s.b,h.head,lod,gleam+.973*shimmer);
        pendants(s.b,h.head,lod,t,h.wind);
        s.b.add(gown(1));
        if(j!=4)scarves(s.b,ident(),1,t,h.wind);
        halo(s.b,ident(),0,t,.243+.117*ss(b,36,39.974));
        aureole(s,ident(),t,.231+.117*ss(b,36,39.974));
    }
    if(j==7){
        auto p=sigil(h);
        s.lamp(p+V(-.596,1.33,.611),0xffdca9,1.713,.177,3.741);
        s.cone(1,s.w.nlight-1,p,.814,.043,.11,.976);
        s.w.key.xyz*=.737;
    }
    if(j==6||j==8){
        dustIn(s,V(0,0,1.17),V(14,8.7,9.34),5436,.0116,0xffce6a,2.83,561,.139);
    }else if(j==7){
        dustIn(s,V(0,-1.37,2.141),V(3.41,2.33,2.38),1336,.0037,0xffd59f,1.33,731,.171);
    }else{
        dustIn(s,V(.191,.531,.641),V(2.87,2.63,2.11),2767,.00171,0xffd189,1.786,217,.089);
    }
}
}
