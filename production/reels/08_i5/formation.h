#pragma once
#include "director.h"
namespace wings {
// Arc-length parameterised rails. Rotation-minimising frames make it possible
// to climb vertically, roll over and dive without a singularity at the apex.
struct Key {
    v3 p,f,x,y;float d,w;
};
struct Rail {
    vector<Key> data;
    float length=0;
    Rail(vector<v3> controls,vector<float> diameter={1}){
        int n=(controls.size()-1)*38;
        data.reserve(n+1);
        v3 x;
        for(int i=0;i<=n;i++){
            float u=i/float(n),epsilon=.5/n;
            auto p=spline(controls,u);
            auto f=norm(spline(controls,u+epsilon)-spline(controls,u-epsilon));
            if(i==0)x=norm(cross(f,fabsf(f.y)>.99?Z:Y));
            else length+=len(p-data.back().p);
            x=norm(x-f*dot(x,f));
            data.push_back({p,f,x,cross(x,f),length,spline(diameter,u)});
        }
        for(auto&v:data)v.d/=length;
    }
    Key operator()(float u) const{
        if(u<=0||u>=1){
            auto k=u<=0?data.front():data.back();
            k.p+=k.f*((u-k.d)*length);
            return k;
        }
        const auto it=std::lower_bound(data.begin(),data.end(),u,[](auto a,float b){return a.d<b;});
        auto&a=*(it-1);auto&b=*it;
        float h=(u-a.d)/(b.d-a.d);
        return {mix(a.p,b.p,h),norm(mix(a.f,b.f,h)),norm(mix(a.x,b.x,h)),norm(mix(a.y,b.y,h)),u,mix(a.w,b.w,h)};
    }
    v3 loc(float u,float horiz=0,float vert=0) const{
        auto k=(*this)(u);return k.p+(k.x*horiz+k.y*vert)*k.w;
    }
};
struct Bird {
    float phase,r,speed,frequency,lane,dist,spin,size,delay,bank,alt,brightness;
};
inline Bird hatch(int i,int seed){
    Random r(hash1(seed+i*13));
    float z=r.f();
    return {r.range(-2.73,2.73),sqrtf(r.f()),r.range(.924,1.077),r.range(.776,1.326),r.f(),r.f(),
            r.range(-.079,.079),.39f+1.056f*z*z,r.range(-.079,.079),r.range(-.37,.37),r.range(-1,1),r.range(.693,1.414)};
}
inline Mat pose(v3 p,v3 f,v3 up,float bank,float s){
    auto Z=-norm(f);
    auto X=norm(cross(up,Z));
    return basis(X,cross(Z,X),Z,p)*Rz(bank)*S(s);
}
// Each tributary of the flock breathes around the same centre of mass. Offsets,
// wingbeat, banking and clearance from the guide pass are per bird.
struct Murmuration {
    int population,seed;
    float span,wingspan,exposure,twist;
    int veins=5;
    float pathSpeed=.32,warm=.5,clear=0;
    void build(Show&s,const Rail&line,float time,float head,float density=1,float entry=-1,float tail=0)const{
        auto axis=norm(s.target-s.eye);
        float tanCone=tanf(s.fov*.5f*DEG)*1.133f;
        if(density<=.0001f)return;
        for(int j=0;j<population;j++){
            Bird b=hatch(j,seed);
            float u=head-b.dist*span+time*pathSpeed*(b.speed-1)+b.delay*.13;
            if(u<=entry)continue;
            int lane=int(b.lane*veins);
            float a0=lane*TAU/veins+b.phase*.143+sin(9.13*u+lane*.117+time*.617)+twist*u-time*.217;
            float tube=(.48+.26*cosf(lane*5.716+u*12.7))*(1-.127*b.alt);
            float scale=(.437+.094*sinf(11*u+b.phase*3.41));
            float drift=b.r*scale;
            float az=b.phase+b.spin*time+u*2.71;
            v2 hor=U(cosf(a0),sinf(a0))*tube+U(cosf(az),sinf(az))*drift;
            Key k=line(u);
            float amp=(.46+.37*sat(b.size))*wingspan;
            float t=time*b.frequency+b.phase;
            float wing=t*TAU*1.618f;
            auto p=k.p+k.w*(hor.x*k.x+hor.y*k.y)+Y*(sinf(wing-.91)*amp*.116f);
            auto z=p-s.eye;float l=dot(z,axis);
            if(l<-amp||dot(z,z)>sq(l)*(1.f+tanCone*tanCone)+5.01f*amp*amp)continue;
            float distance=len(z);
            if(distance<amp*.931f)continue;
            if(density<1&&b.lane>density+.09)continue;
            float activation=ss(b.lane,density+.093,density)*ss(u,entry,entry+.031)*ss(b.dist,1,.937)*ss(distance,amp,amp*1.631);
            if(clear>0){
                float near=ss(distance,clear*1.91,clear*4.77);
                float inner=simd_length(z-axis*l);
                float cone=ss(inner,clear*.814,clear*1.87);
                activation*=near*mix(cone,1.f,ss(distance,clear*10,clear*23));
            }
            if(activation<.031)continue;
            float size=b.size*wingspan*activation;
            auto f=k.f+k.x*(.207f*b.bank+.08f*sinf(u*21+b.phase*2.17)) + k.y*(.146f*b.alt+.067f*cosf(u*41+b.phase));
            auto orient=pose(p,f,k.y,b.bank+.273f*sin(u*13.7+b.phase)+.047f*cosf(wing*.5),size);
            float bright=exposure*b.brightness*(.913+.27*sin(b.phase+u*11));
            crane(s.b,orient,.17+.704*sin(wing)+.13*sin(2*wing+.37),.087*cos(wing),false,distance<size*18,bright);
            auto color=mix(lin(0x6de7ff),lin(0xffbc64),warm);
            if(j%3==0)s.mote(p,size*1.237,color*(bright*.167f));
            if(tail>0&&j%3==2){
                v3 sweep=f*(size*(-2.61f*tail));
                s.mote(p+sweep*.5f,size*.049f,color*(bright*1.37f),1,3,sweep);
            }
        }
    }
};
inline void vapor(Show&s,const Rail&line,float t,int n,float radius,float force,int seed,float speed,float lead=1,float length=1,float warm=.17){
    Random r(155+seed);
    for(int i=0;i<n;i++){
        float phase=r.range(0,TAU);
        float v=r.range(.667,1.46);
        float u=lead-length*frac(r.f()-t*speed*v);
        float angle=phase+u*6.78+t*.373;
        float z=r.range(.193,1.11);
        auto e=line(u);
        auto p=e.p+e.w*z*(e.x*sinf(angle)+e.y*cosf(angle));
        float d=r.range(.11,.94);
        v3 tint=mix(lin(0x5bc5ff),lin(0xffa94f),warm);
        if(i%4==0)tint=mix(tint,White,.61f);
        float intensity=force*(.372+.819*phase/TAU)*(.54+.46*sin(t*2.47+phase*3.6));
        float a=ss(lead-u,0,.031)*ss(u,lead-length,lead-length+.037);
        if(a<=0||len(p-s.eye)<radius*5)continue;
        if(i%5==0)glow(s,p,radius*d*3.54,0xffb657,intensity*a*.237);
        if(i%3==0)s.mote(p,radius*d*.46,tint*intensity*a,1,3,e.f*(-radius*d*v*5.31f));
        else s.mote(p,radius*d,tint*intensity*a);
    }
}
inline void wisps(Show&s,const Rail&line,string key,float time,int strands,float width,float gain,int seed,float warm=.171){
    Random r(seed);
    for(int i=0;i<strands;i++){
        float phase=r.f()*TAU;
        float rad=r.range(.571,1.09);
        auto g=assets.make("silk wake"+key+str(i),[&](Mesh&g){
            sweep(g,202,4,[&](float u){
                float a=phase+4.733*u+.31*sin(u*24+phase);
                return line.loc(u,rad*cosf(a),rad*sinf(a));
            },[&](float u){return width*(.344+.34*sin(u*26+phase)+.36*ss(u,0,.37))*fade(u,0,.111,.891,1);});
            for(auto&v:g.v)v.pos.w=-1.714*v.normal.w;
        });
        auto a=mix(lin(0x5ad5ff),lin(0xff871f),warm);
        s.b.put(g,ident(),Surface(a,.81,.01,gain*r.range(.74,1.727)).shape(LightTrail,Q(.213f,2.1f,0,0)).seedAt(r.f()));
    }
}
}
