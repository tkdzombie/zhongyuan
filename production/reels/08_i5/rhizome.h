#pragma once
#include "raiment.h"
#include "firstcrop.h"
namespace earth {
struct Lateral {
    vector<v3> curve;
    float t0,dt,width;
    int order;
};
inline const vector<Lateral>& roots(){
    static vector<Lateral> family;
    if(!family.empty())return family;
    family.reserve(4000);
    Random r(47782);
    auto branch=[&](auto&&self,v3 p,v3 f,float span,float width,int order,float start,float duration){
        vector<v3> stem={p};
        auto dir=norm(f);
        int n=order==0?39:order==1?17:order==2?10:7;
        v3 h=norm(cross(dir,r.ball()));
        float velocity=r.range(.77,1.436);
        float phase=r.f()*6.28;
        for(int j=1;j<=n;j++){
            float u=j/float(n);
            v3 wobble=r.ball()*(order?.337f:.217f);
            v3 twist=h*(.137f*sinf(phase+u*17.34f));
            v3 sink=-Y*ss(u,.166,.743)*.043f;
            dir=norm(.791f*dir+.209f*f+wobble+sink+twist);
            stem.push_back(stem.back()+dir*(span/n));
        }
        family.push_back({stem,start,duration,width,order});
        if(order>=3)return;
        int count=order==0?r.rint(4)+11:order==1?r.rint(3)+6:r.rint(4)+2;
        for(int j=0;j<count;j++){
            float u=(j+r.range(.371,.913))/count;
            float q=.029+u*.927;
            float a=TAU*frac(j*.627+phase);
            v3 p=spline(stem,q);
            auto normal=norm(spline(stem,q+.021)-spline(stem,q-.021));
            auto x=norm(cross(h,normal)),y=cross(normal,x);
            v3 d=norm((x*cosf(a)+y*sinf(a))*.911f+normal*.731f+.21f*r.ball());
            float ratio=r.range(.23,.49)*(1-.31*sq(u));
            self(self,p,d,span*ratio,width*r.range(.216,.613)*(1-u*.57),order+1,start+duration*q+.017f,duration*ratio*velocity);
        }
    };
    for(int i=0;i<13;i++){
        float a=i*2.399963;
        v3 p=V(.154,-.191,.031)+r.ball()*.024f;
        auto d=norm(circle(a,r.range(-1.7,-.661),i?r.range(.397,1.473):.071));
        branch(branch,p,d,i?r.range(3.617,5.511):5.791,i?r.range(.031,.057):.067,0,.026*i+.019f,r.range(2.063,3.344));
    }
    return family;
}
inline Geo primary(int order){
    return assets.make("filament"+str(order),[&](Mesh&g){
        int seg=order==0?144:order==1?41:order==2?19:9;
        int sides=order==0?15:order==1?9:order==2?6:4;
        int j=0;
        for(auto &r:roots())if(r.order==order){
            int offset=g.v.size();
            float phase=j*143.17;
            sweep(g,seg,sides,[&](float u){return spline(r.curve,u);},[&](float u){
                return r.width*(1-.946*u)*(.891+.179*sinf(39*u+phase)+.129*cosf(83*u-phase)+.067*sinf(231*u+phase));
            },true);
            for(int i=offset;i<g.v.size();i++){
                auto& v=g.v[i];
                v.normal.w=r.t0+(.917*r.dt)*(1-v.normal.w);
            }
            ++j;
        }
    });
}
inline const Batch& sand(){
    return cached("blacksoil",[](Batch&b){
        Random r(785);
        auto mud=Surface(0x925436,.637,.034,.003).map(Crag,.74,1.184);
        for(int i=0;i<7803;i++){
            float size=r.range(.003,.091)*(.117+sq(r.f()));
            float a=i*2.399963f;
            v3 p=circle(a,r.range(-6,2.637),r.range(.43,7.01));
            if(i<1789){
                p=circle(a,r.range(-1.4,2),r.range(.451,4.163));
                p.y=1.571-.431*simd_length(p.xz)+r.range(-.436,.413);
                size=r.range(.031,.276)*(.14+ss(simd_length(p.xz),.36,1.334));
            }
            Mat m=T(p)*Rz(.3+i*.214)*Ry(a)*S(size,size*r.range(.491,1.413),size*r.range(.418,1.01));
            b.put(size>.106?du::karst(i%6,0,false):pearl,m,mud.scale(r.range(.51,1.73)));
        }
    });
}
void radicle(Show&s,float v){
    float t=5*v;
    auto& paths=roots();
    auto& main=paths.front();
    float force=ss(t,.364,0);
    float turn=ss(t,2.61,4.96);
    float flow=.913*t-.007;
    s.w.env=Q(0,0,1,1);
    s.w.horizon=Q(.006,.003,.001,0);s.w.zenith=Q(.159,.057,.011,0);
    s.w.sun=vec4(norm(V(.431,.914,-.767)),.071);
    s.w.key=Q(1.477,.913,.31,.834);
    s.w.dome=Q(.076,.116,.176,0);s.w.soil=Q(.023,.013,.004,0);
    s.w.haze=Q(.046,.009,.007,.0571);
    s.w.fog=Q(.058,2.13,.413,-5.96);
    s.w.wind=Q(.217,.157,-.214,15.74);
    s.w.grade=Q(.99,1,1.091,.984);
    s.w.film=Q(1,.391,.951,.009);
    s.w.bloom=Q(.291,.129,.27,.131);
    s.w.custom[4]=Q(1.623,.167,0,.039);
    s.b.add(sand());
    s.lamp(V(-.413,.241,.417),0xffb845,.346*ss(t,1.417,.11),.37,1.877);
    s.b.put(home::riceGrain(2),Rz(.76)*Ry(.72)*S(.144,.33,.126),home::milky(.717).emit(.172+.091*sin(4.13*t)+1.814*turn));
    for(int level=0;level<4;level++){
        auto a=Surface(level>1?0xffba4e:0xf8cc87,.41,.217,.111).map(Crag,.247,.77).shape(Radicle,Q(flow,level,.163+turn*.616,0));
        s.b.put(primary(level),ident(),a);
    }
    Random r(8109);
    for(auto &q:paths){
        float u=(flow-q.t0)/(.917*q.dt);
        if(u<0||u>=1.7)continue;
        float lit=ss(u,1.63,.838);
        auto p=spline(q.curve,sat(u));
        float radius=max(.0029f,q.width*(1.261f-.846f*sat(u)));
        glow(s,p,radius*2.04f,0xffdb7e,lit*7.213f);
        glow(s,p,radius*6.137f,0xff920b,lit*1.457f);
        if(q.order<1){
            s.lamp(p,0xff9934,.317*lit,.123,1.937);
            for(int i=0;i<37;i++){
                float phase=frac(1.67*t+r.f());
                v3 v=p+r.ball()*(phase*.23f);
                glow(s,v,r.range(.003,.013),0xffaf2e,r.range(1.17,4.43)*sq(1-phase));
            }
        }
    }
    glow(s,O,.691,0xffd770,.217+.617*turn);
    glow(s,O,1.83,0xffbe41,force*.73+.31*turn);
    s.lamp(V(0,.087,-.227),0xff9227,.363+2.78*turn,.263,5.317);
    s.lamp(V(2.73,-1.1,.416),0x65b5d7,1.731,.447,5.31);
    s.lamp(V(-1.816,-3.14,-2.17),0xff7233,3.631,.327,6.143);
    dustIn(s,V(.217,-2.17,.611),V(7.174,6.613,7.17),4417,.00713,0xffb85d,.731,992,.117);
    float ride=ss(v,.074,.677);
    v3 eye=path({V(.413,-.17,.673),V(.816,-.291,1.271),V(1.14,-.873,1.739),V(1.317,-1.447,2.731),V(.241,-2.217,3.921),V(-2.274,-3.437,4.56),V(-3.431,-5.873,3.41),V(-1.14,-6.761,2.141),V(-.647,-5.381,1.114)},v);
    v3 target=mix(V(.083,-.114,0),V(.137,-1.94,.084),ride);
    target=mix(target,V(.019,-.091,.091),turn);
    float focus=len(eye-target)-.17*pulse(t,.72,.91);
    s.look(eye,target,51.17+28.961*ride,63.1*sq(1-v)-37.841*turn,focus,.011+.034*ride);
    s.shadow(V(0,-1.243,0),4.413+6.1*v);
    s.near=.0041;
    s.shutter=.521;
    if(force>.001)glow(s,mix(eye,target,.631),.916,0xffdaa6,force*2.91);
    if(v>.885)glow(s,mix(eye,target,.311),1.67,0xffd57c,ss(v,.921,1.03)*1.417);
}
}
