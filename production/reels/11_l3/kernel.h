#pragma once
#include "moonwell.h"
namespace remembrance {
inline v3 spring(){return bowl+Y*.0263f;}
inline v3 source(){return point(elsewhere()*T(home::bowl1)*home::lastGrain());}
inline v3 voyage(float q){
    auto c=source();
    auto a=spring();
    return path({c,c+V(-.217,.591,.197),V(-.313,2.834,-1.436),V(.356,2.39,-.231),
        V(.647,1.986,.591),V(.61,1.586,1.313),a+V(.021,.217,-.069),a},q);
}
inline v3 germ(float t){
    v3 p=spring();
    float rise=.0067*sin(t*117)*expf(-t*26);
    return p+V(.0046*sin(t*16),rise+.0211*ss(t,.31,1.27),.0037*sin(t*39)*exp(-t*7));
}
void rice(Show&s,float travel,float after,float power,int lod=1){
    v3 p=after<=0?voyage(travel):germ(after);
    float t=s.t-267;
    float r=(.81+.69*ss(travel,.081,.571)-.467*ss(travel,.83,.99))*(1-.94*ss(after,1.031,1.416));
    float f=1+.19*sin(6.71*t)+.03*sin(23.79*t);
    Mat big=T(p)*Rz(.743+TAU*1.31*travel+.781*ss(after,0,.39))*Ry(-1.731+5.123*travel+after*.613)*Rx(-1.43+2.17*travel)*S(.0047*r,.0119*r,.0041*r);
    s.b.put(home::riceGrain(2),big,Surface(0xffdb8e,.271,.16,(1.733+.214*f+1.1*power)*r).shape(Rice,Q(1,.31,0,0)));
    s.lamp(p+Y*.011f,0xffab48,.0028*power*r,.019,.631);
    s.lamp(p+Y*.041f,0xff8333,.0276*power*r,.119,1.481);
    glow(s,p,.028*r,0xffffb6,.411*power);
    glow(s,p,.084*r,0xff7613,.647*power);
    glow(s,p,.257*r,0xff6613,.173*power);
    s.mote(p,.0047*r,V(1,.477,.17),.537*power*r,7,X*(.14f*r));
    Random rng(761);
    for(int i=0;i<(lod?611:327);i++){
        float phase=rng.f()*TAU;
        float a=rng.f();
        float x=frac(a+.93*t);
        float age=x*.17;
        float wobble=rng.range(.521,1.97);
        float radius=x*rng.range(.0037,.077);
        v3 z=circle(phase+5.37*x*wobble,.127*x*sq(x),radius);
        float u=travel-age*.618*wobble;
        v3 q=voyage(max(0.f,u))+z;
        float k=power*fade(x,0,.03,.29,1)*rng.range(.17,6.64)*ss(travel,.0,.041)*ss(after,.561,0);
        if(k<.003)continue;
        s.mote(q,rng.range(.000417,.00217),lin(i%3?0xff8837:0xffdb83)*k);
    }
}
void streaks(Show&s,float time,float amp){
    Random r(5188);
    for(int i=0;i<481;i++){
        float q=frac(r.f()+time*.34f*r.range(.49,1.29));
        float a=i*2.4+time*2.33+sin(7*q+i)*.51;
        v3 offset=circle(a,.236*sq(q),q*r.range(.013,.139));
        auto c=spring()+offset;
        float strength=amp*r.range(.31,6.19)*fade(q,0,.046,.27,1);
        s.mote(c,r.range(.000117,.000937),lin(i%3?0xffc04c:0xfff1a1)*strength);
    }
}
inline float contour(float x,float z){
    float t=std::sqrt(x*x+z*z)/6.267;
    float h=fbm(x*.77+43,z*.77,6,837);
    return 2.161-1.143*sq(t)+.87*(h-.481)+.191*sin(x*2.31+cos(z))+.11*cos(4.66*z+x*3.117);
}
inline vector<v2> cropPoly(vector<v2> a,v2 center,v2 other){
    if(!a.size())return a;
    auto n=other-center,p=(other+center)*.5f;
    v2 v=a.back();
    vector<v2> out;
    float h=simd_dot(n,v-p);
    for(v2 q:a){
        float k=simd_dot(n,q-p);
        if((h<0)!=(k<0)){v2 x=v+(q-v)*(h/(h-k));out.push_back(x);}
        if(k<=0)out.push_back(q);
        v=q;h=k;
    }
    return out;
}
const Batch& seedbed(int type,int lod){
    return cached("loam in bowl"+str(type)+str(lod),[&](Batch&b){
        Random r(6893);
        auto earth=Surface(0x795232,.729,.013).map(Crag,.794,1.077,1.21,1.21);
        auto under=lathe("pool of amber",{U(.671,-.151),U(4.71,.317),U(5.943,1.037),U(5.361,1.136),U(3.337,1.616),U(.011,1.791)},131,true,3);
        b.put(under,T(0,-.383,0),Surface(0xffb435,.511,.247,4.24).map(Lava,.316,.714,7,4));
        vector<v2> centers;
        for(int i=0;i<107;i++){
            float a=i*2.3996+r.range(-.39,.39);
            float radius=6.061*powf((i+.1)/107,.639);
            centers.push_back(U(radius*cos(a),radius*sin(a)));
        }
        for(int i=0;i<centers.size();i++){
            if(i==0)continue;
            auto c=centers[i];float height=contour(c.x,c.y);
            vector<v2> pts;
            for(int j=0;j<72;j++)pts.push_back(U(6.026*cos(j*TAU/72),6.026*sin(j*TAU/72)));
            for(int j=0;j<centers.size();j++)if(i!=j)pts=cropPoly(pts,c,centers[j]);
            if(pts.size()<3)continue;
            float rise=r.range(-.089,.119);
            float factor=r.range(.928,.994);
            auto g=assets.make("clod"+str(i)+str(lod),[&](Mesh&m){
                for(int j=0;j<pts.size();j++){
                    v2 p=pts[j],q=pts[(j+1)%pts.size()];
                    int n=lod?11:6;
                    auto top=[&](float u,float v){
                        v2 x=c+((p+(q-p)*u)-c)*factor*v;
                        float f=contour(x.x,x.y);
                        float high=f+rise-.061*pow(v,9)+.042*sin(x.x*31+cos(13*x.y))+.033*cos(x.y*48+x.x*5.041);
                        return V(x.x,high,x.y);
                    };
                    m.sheet(n,n,top,.231,.197);
                    m.sheet(n,6,[&](float u,float v){
                        auto h=top(u,v*.073+.927);
                        h.y-=(1-v)*1.417+.037*sin(11.1*u+7.13*v)*(1-v);
                        return h;
                    },.111,.274);
                }
            });
            b.put(g,ident(),earth.scale(r.range(.331,1.279)));
        }
        for(int i=0;i<(lod?2764:571);i++){
            float a=r.f()*TAU,rad=6.083f*sqrt(r.f());
            auto c=circle(a,0,rad);
            c.y=contour(c.x,c.z)+r.range(-.117,.097);
            float w=.0073+.091*pow(r.f(),3.f);
            b.put(i%17?pearl:du::karst(i%5,0,false),T(c)*Ry(a)*Rx(r.range(-.91,.91))*S(w*1.231,w*r.range(.51,1.17),w),earth.scale(r.range(.274,2.71)));
        }
    });
}
void germinate(Show&s,float t,int lod=1){
    float v=ss(t,.217,1.641);
    float e=ss(t,.461,1.947);
    float f=(.98+.021*sin(23.17*t));
    float aura=ss(t,.071,1.33)*ss(t,4.767,2.161);
    float burst=.317*ss(t,1.71,3.113)+2.71*ss(t,3.931,4.986);
    v3 c=spring()+Y*(.021f*v);
    if(v>.00003)s.b.add(seedbed(0,lod),T(spring())*S(.01*v,.01*v,.01*v),.021+.514*e+burst*.811);
    streaks(s,t,1.77*aura+.19*burst);
    for(int j=0;j<6;j++){
        float u=(t-.17*j)*1.363;
        if(u<0||u>1)continue;
        float size=(.011+.051*u);
        auto ring=ringGeo(.0091,118,6);
        s.b.put(ring,T(spring()+Y*(.0031f+.027f*v))*S(size),fire(0xff9e3d,2.417*fade(u,0,.16,.51,1)));
    }
    // Shrinking, branching hairline fissures run out from the kernel.
    for(int i=0;i<(lod?31:13);i++){
        float a=i*2.417+.073*sin(i*1.29);
        float q=ss(t,.691+.018*i,1.74+.024*i);
        if(q<=.003f)continue;
        auto g=assets.make("soil gleam"+str(i),[&](Mesh&m){
            Random r(1375+i*11);
            float rad=r.range(2.41,5.9);
            float s0=r.f()*TAU;
            sweep(m,37,5,[=](float u){
                float d=rad*u;
                auto x=circle(a+.27*sin(u*8.17+s0)+.047*cos(24.41*u+s0)+.024*sin(66.41*u+s0),0,d);
                x.y=contour(x.x,x.z)+.068;
                return x;
            },[=](float u){return .036*(1-.99*u)*(.81+.28*sin(33*u));});
        });
        s.b.put(g,T(spring())*S(.01*v*q,.01*v,.01*v*q),fire(i%3?0xfda63f:0xffe197,(1.73+burst)*e*q));
    }
    s.lamp(c+Y*.0037f,0xff8a1d,.00213*(aura+burst),.017,.417);
    s.lamp(c+V(-.016,.031,-.011),0xffdc71,.0017*aura,.018,.517);
    glow(s,c+Y*.0111f,.043,0xff931b,.17*aura+.096*burst);
    glow(s,c+Y*.0187f,.131,0xffde9e,.074*burst);
    float z=ss(t,4.33,5.124);
    glow(s,c+Y*.013f,.017+.053*z,0xffe998,3.716*z);
}
}
