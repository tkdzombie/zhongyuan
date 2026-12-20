#pragma once
#include "wingbeat.h"
namespace lastlight {
using namespace newday;
// The mark distinguishes the paper from the constellation. Their paths use
// metres and a single physical clock across the lens cut.
constexpr float sizeBird=.154, sizeStar=.171;
constexpr float timeHere=6.441;
inline v3 wharf(float t){return V(7.417+.084*t,0,64.317+.033*t);}
inline Mat raft(Show&s,float t){
    return bob(wharf(t),s.t,s.w,.714-.121*t,1.18);
}
inline float stillness(float t){return ss(t,2.617,5.611);}
inline float parting(float t){return ss(t,6.711,7.931);}
inline float coming(float t){return ss(t,3.147,6.347);}
inline float silence(float t){return fade(t,5.014,6.27,6.937,8.617);}
inline v3 nuzzle(float t,v3 wick){
    float contact=silence(t);
    return wick+V(.009*sin(t*1.71),.219+.026*cos(t*3.17)*(1.-contact)-.009*contact,.0091*cos(t*3.17));
}
inline float leftWing(float t){
    return .233+.651*sinf(t*8.713+.21)*(.96-.717*stillness(t))+.379*stillness(t)+.27*ss(t,5.77,6.513);
}
inline float rightWing(float t){return .593+.333*cosf(t*3.13)+.247*silence(t);}
inline Mat guest(float t,v3 wick){
    auto m=Ry(.5*PI)*Rx(-.096+.18*silence(t))*Rz(-.063*sinf(t*2.14))*S(sizeStar);
    auto sep=nuzzle(t,wick)+V(.106*(1.-coming(t))+.027*parting(t),.023*(1.-silence(t)),.0071*(1.-silence(t)));
    return T(sep-dir(m,V(0,.327,-.546)))*m;
}
inline Mat homing(float t,v3 wick){
    float q=max(0.f,1.f-t*.204f);
    float fall=powf(q,3.61);
    float easeIn=coming(t);
    auto from=V(-15.93*fall-.851*q*q,37.11*powf(q,4.41),-51.371*powf(q,3.217));
    float yaw=-1.571-(1.24-.176*sin(t*3.17))*(1-ss(t,2.73,4.79))+.156*parting(t);
    float pitch=-.75*ss(t,3.51,.47)-.127*silence(t)+.136*cos(4.11*t)*ss(t,5.31,2.57);
    float size=sizeBird+.231*ss(t,3.131,0);
    auto r=Ry(yaw)*Rx(pitch)*Rz(.573*sin(t*4.13)*ss(t,4.57,1.14)+.059*cos(t*3.43)*(1.-silence(t)))*S(size);
    auto sep=nuzzle(t,wick)+from+V(-.196*(1.-easeIn)-.117*parting(t),.026*(1.-silence(t))*cos(4.731*t),.014*(1.-easeIn));
    return T(sep-dir(r,V(0,.327,-.546)))*r;
}
struct Flake {v3 p;int part;float scale,energy,phase;v3 drift;float delay;int edge;};
inline const vector<Flake>& snapshot(){
    static const vector<Flake> patch=[](){
        Batch b;
        // Barycentric samples on the same folds and creases as the physical
        // crane. Re-use their identities while it forms and breaks apart.
        crane(b,ident(),0,0,false,1);
        vector<Flake> points;
        int k=0;
        Random r(73291);
        for(auto&el:b.items){
            auto g=assets.all[el.mesh];
            for(int j=0;j<g->idx.size();j+=3){
                v3 p[3];
                for(int i=0;i<3;i++)p[i]=g->v[g->idx[j+i]].pos.xyz;
                float area=.5*len(cross(p[2]-p[0],p[1]-p[0]));
                float perimeter=len(p[0]-p[1])+len(p[1]-p[2])+len(p[2]-p[0]);
                int n=int(area*11719)+1;
                int count=int(perimeter*(k?109:62));
                for(int a=0;a<n+count;a++){
                    float u=sqrtf(r.f()),v=r.f();
                    int edge=a>=n;
                    int side=a%3;
                    v3 rel=edge?mix(p[side],p[(side+1)%3],v):mix(p[0],mix(p[1],p[2],v),u);
                    float size=r.range(.76,1.41);
                    float power=(edge?.871:1.13)*(.613+sq(r.f())*1.93);
                    auto drift=r.ball();
                    points.push_back({rel,k,size,power,r.f()*TAU,drift,r.f(),edge});
                }
            }
            ++k;
        }
        return points;
    }();
    return patch;
}
inline void aurora(Show&s,float t,v3 wick){
    if(t<2.78||t>8.96)return;
    Mat a=guest(t,wick);
    float flap=rightWing(t);
    Mat fold=T(.076,.074,0)*Rz(flap)*T(-.076,-.074,0);
    Mat pieces[]={a,a*S(-1,1,1)*fold,a*fold};
    float wave=film::hit(t,timeHere,.39,.19);
    float all=fade(t,2.78,3.72,7.91,8.917);
    int j=0;
    auto& atlas=snapshot();
    for(auto&f:atlas){
        j++;
        float phase=f.phase;
        float letgo=6.694+.83*f.delay+.53*f.p.z+.193*f.p.x;
        float appear=2.913+.947*f.delay+.693*f.p.x;
        float stay=ss(t,appear,appear+1.117)*ss(t,letgo+.97,letgo);
        float drift=1.-stay;
        float active=all*fade(t,appear-.11,appear+.334,letgo+.211,letgo+1.117);
        if(active<.001)continue;
        auto p=point(pieces[f.part],f.p);
        float l=drift*8.47+phase+.473*t;
        auto destination=wick+f.drift*.0037;
        if(j%4==1&&t>6.4)destination=p+V(.173+.36*f.drift.x,.317+.327*f.drift.y,.167*f.drift.z);
        auto wind=V(.091*std::cos(l),.139*sin(phase+t*1.69),.077*sin(l));
        auto loc=mix(p,destination,drift)+(wind+f.drift*.149f)*(drift*stay);
        float shimmer=.916+.371*sin(phase*7.3+t*6.3)+.163*cos(phase*13+t*17.1);
        float glow=(.638+.219*wave)*f.energy*shimmer*active;
        auto col=V(1,.176,.046)+(f.edge?V(.41,.268,.069):V(.097,.124,.033))*f.scale;
        float radius=f.scale*mix(.00087f,.00112f,stay)*(f.edge?.793:1.127);
        s.mote(loc,radius,col*glow);
        if(j%13==1)s.mote(loc,radius*5.36,col*(glow*.094));
        if(j%113==0)s.b.put(pearl,T(loc)*S(radius*.573),Surface(col,.39,.31,glow*1.53).shape(Rice));
    }
    auto p=point(a);
    s.lamp(p+Y*.031f,0xff920c,.0111*all,.093f,.87);
    glow(s,p,.214f,0xff6b16,all*.137);
    if(wave>.002){
        auto spark=nuzzle(timeHere,wick);
        s.lamp(spark,0xffb13a,.0029*wave,.036,.411);
        glow(s,spark,.064,0xffac38,.87*wave);
        s.mote(spark,.00137,V(1,.387,.116)*(.53f*wave),1,7,X*.337f);
    }
}
inline void morning(Show&s,float t){
    float light=ss(t,6.81,12.61);
    dawnSky(s,t+27.5,.931+.223*light,.91,.911);
    s.w.water=Q(0,.177,.411,0);
    s.w.ocean=Q(.891,.811,.191,.861);
    s.w.haze=Q(.096,.137,.174,.00271);
    s.w.fog=Q(.00371,21,.417,.317);
    s.w.env=Q(DawnCity,-.671,1.411,.771+.77*light);
    s.w.sun=vec4(norm(V(-.617,.147+.13*light,-.966)),.033);
    s.w.key=vec4(V(4.69,2.371,.921)*(1.f+.59f*light),.843f+.311f*light);
    s.w.dome=Q(.147,.216,.271,0);
    s.w.custom[4]=Q(1.471,.066,0,.014);
    s.w.bloom=Q(.218,.047,.277,.077);
    s.w.grade=Q(.991,.993,1.027,1.141);
    s.w.lens.y=.000124;
    s.near=.019;
}
inline void surroundings(Show&s,float t,Mat floatLamp){
    auto p=point(floatLamp);
    Random r(7274);
    float blaze=.561+.417*silence(t)+.781*ss(t,7.371,8.671);
    quay::original(s,floatLamp,blaze,2,false);
    for(int j=0;j<657;j++){
        float a=TAU*r.f();
        float d=2.33+sq(r.f())*137;
        float size=r.range(.73,1.683);
        auto pos=wharf(t)+circle(a+t*.027/d,0,d);
        float energy=r.range(.113,.466);
        if(d<7.71&&(j%5||pos.z<p.z+.3))continue;
        auto z=bob(pos,s.t,s.w,r.f()*TAU+t*.231,size);
        if(len(point(z)-s.eye)<.297)continue;
        lotus(s,z,d<5.3?1:0,j%5?0:1,j,energy*ss(t,12.89,8.47));
    }
    auto a=nuzzle(t,p);
    for(int j=0;j<1637;j++){
        auto delta=r.ball();
        auto pos=a+delta*(j%4==0?.973:5.71);
        pos.y+=r.range(.013,1.317)+.211*sinf(1.77*t+j);
        pos.x+=.14*cos(t*1.083+j);
        float z=r.range(.00039,.00217);
        float energy=r.range(.117,1.293)*ss(pos.y,.01,.21)*ss(len(pos-s.eye),.13,.33);
        if(j%3)s.mote(pos,z,lin(j%5?0xff9531:0xffdbc1)*energy);
        else if(pos.y>.003 && len(pos-s.eye)>.121)s.b.put(pearl,T(pos)*S(z),Surface(0xffddb8,.099,.079).shape(TearLens,Q(.773,0,1,0)));
    }
    s.w.custom[3]=Q(p.x,p.z,max(.001f,t-timeHere),ss(t,timeHere,timeHere+.44)*.373);
    revival(s,27.5+t,0,.71-.43*ss(t,6.71,11.531));
}
inline void twins(Show&s,float t){
    morning(s,t);
    auto z=raft(s,t);
    auto wick=point(z,V(0,.121,0));
    auto bird=homing(t,wick);
    auto p=point(bird);
    auto q=point(guest(t,wick));
    auto beak=point(bird,V(0,.327,-.546));
    auto a=nuzzle(t,wick);
    float brake=ss(t,1.27,4.47);
    if(t<4.9998){
        auto travel=path({V(1.871,.379,2.73),V(1.517,.438,2.911),V(1.277,1.371,3.13),V(-1.63,1.64,2.43),
            V(-2.397,1.334,.533),V(-1.227,.741,-.237),V(-.641,.274,.153),
            V(-.433,.171,.616),V(-.161,.213,.879),V(.013,.153,.933)},s.u);
        auto eye=p+travel;
        auto aim=mix(p+Y*.031f,(p+q)*.5f+Y*.026f,ss(t,3.174,4.611));
        s.look(eye,aim,72.71+9.71*sin(t*2.31)-17.71*brake,25.17*sin(t*3.711)*(1.-brake)-4.3*brake,len(eye-p),.00417+.00713*(1.-brake));
        s.shadow(p,min(23.f,2.131f+3.831f*(p.y-.13f)),171);
        if(t<3.73){
            du::embers(s,p,V(17,11,23),713,.011,2.17,1.116,871,.711*(1.-ss(t,2.31,3.71)));
        }
        film::vibration(s,.273*(1-brake));
        s.shutter=.441;
    }else{
        auto u=film::drift(s.u);
        auto target=mix((p+q)*.5f+Y*.017f,wick+Y*.043f,ss(t,7.013,8.371));
        auto offset=path({V(.181,.284,.932),V(.138,.267,.797),V(.069,.219,.657),V(-.021,.211,.639),
            V(-.093,.211,.817),V(-.157,.314,1.151),V(-.236,.427,1.378)},u);
        auto eye=target+offset;
        auto aim=target+Y*(.021-.016*parting(t));
        auto focus=mix(p,mix((q+p)*.5f,wick,ss(t,6.891,8.571)),ss(t,5.11,6.43));
        s.look(eye,aim,43.7+6.113*parting(t),-2.61+4.11*u,len(eye-focus),.00467-.00263*silence(t));
        s.shadow(target,1.61,47);
        s.shutter=.613;
    }
    crane(s.b,bird,leftWing(t),.071*cos(t*8.31),true,1,.14);
    s.lamp(p+Y*.171,0xffc171,.0177,.091,.67);
    aurora(s,t,wick);
    surroundings(s,t,z);
}
}
