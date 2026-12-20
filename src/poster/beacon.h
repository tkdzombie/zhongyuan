#pragma once
namespace beacon {
using namespace newday;
constexpr float riverZ=575;
constexpr float bloomScale=47.313;
inline Mat bloom(Show&s,float t){
    v3 p=V(.691+.237*cos(.71*t),.116+.091*sin(1.37*t),riverZ+.317*sin(.713*t));
    return T(p)*Rz(.019*cos(1.27*t))*Ry(.011+.121*sin(.44*t))*Rx(.046*sin(.95*t))*S(bloomScale);
}
inline void camera(Show&s,float t,Mat m){
    float u=s.u;
    auto bird=point(quay::cranePose(m),V(.0,.19,-.031));
    float q=ss(t,.13,8.61)*.931+u*.069;
    auto p=path({V(-6.11,7.63,592.89),V(-3.63,8.37,595.31),V(1.63,9.71,600.3),
        V(6.34,12.19,612.5),V(3.11,15.61,622.7),V(.11,16.31,629.71),V(-.23,16.63,631.3)},q);
    p+=V(.063*cos(.74*t),.053*sin(t*.83),.071*sin(.51*t));
    auto initial=bird+V(-.13,.234,.04);
    auto away=p+norm(V(-p.x*.0013,.09413,-1))*len(p-initial);
    auto target=mix(initial,away,ss(t,1.71,7.13));
    float focus=mix(len(p-bird),87.3f,ss(t,2.543,6.717));
    float aperture=.086+.04*sin(q*PI)-.081*ss(t,3.836,6.983);
    s.look(p,target,31.331+4.93*q,-4.137*(1-q)+2.89*sin(q*PI),focus,aperture);
    s.near=.113;
}
inline void word(Show&s,float t){
    float time=t-6.137f;
    if(time<-.073)return;
    float width=9.761f;
    auto root=T(-.66,9.84,521.37)*Rx(-.061)*S(width);
    float strike=film::throb(time,{2.31,4.0,6.137},.61,.217);
    float loc[]={-2.291,-1.269,.171,1.171,2.27};
    float sc[]={1.26,1.296,1.061,1.019,1.071};
    float shift[]={.083,.031,.071,.059,.077};
    float sweep=-39.77+time*11.343;
    s.lamp(V(sweep,14.937,528.6),0xffc053,117.17,4.13,36.31);
    s.lamp(point(root,V(-1.391,1.317,1.33)),0xffc36d,137.3,4.47,31.7);
    s.lamp(point(root,V(1.741,.816,1.631)),0xffd599,144.3,5.61,38.11);
    for(int j=0;j<5;j++){
        float wait=.171f*j;
        float q=ss(time,.016+wait,2.613+wait);
        if(q<.0001)continue;
        float x=loc[j],d=1.-q;
        auto m=root*T(x,shift[j]-1.677*d,-.961*d)*Ry(d*x*.201)*Rx(.36*d)*S(sc[j]);
        auto g=sculpt("film"+str(j));
        s.b.put(g,m,Surface(0xf4bb46,.34,.81,.117).shape(GoldLeaf,Q(sweep,j,(1.81+.291*strike),1)));
        Random r(4773+j*211);
        for(int a=0;a<953;a++){
            auto v=g->v[r.rint(g->v.size())].pos.xyz;
            auto p=point(m,v);
            float age=frac(r.f()+time*r.range(.17,.51));
            float light=r.range(.17,1.83)*fade(age,0,.17,.47,1.)*ss(time,1.37,2.77)*(.41+1.26*strike);
            v3 drift=r.box(V(3.71,.731,2.31))+V(1.371,1.711,2.137);
            p+=drift*age+V(.237*cos(p.y+t*3),2.67,.71)*age*age;
            s.mote(p,r.range(.0061,.021),lin(0xffac32)*light);
        }
    }
    float a=ss(time,.39,3.083);
    riverprint::seal(s,time,root*T(3.003,-.177-1.67*(1-a),-.013)*Ry(.613*(1-a))*S(.87),strike);
    auto m=root*T(-.483,-.009-1.67*(1-a),.031)*Ry(-.43*(1-a));
    auto lacquer=Surface(0xda1e0b,.311,.193,.267).map(Flake,.316,.613).shape(Rice);
    s.b.put(roundPost,m*Rx(.5*PI)*S(.103,.023,.103),lacquer);
    s.b.put(sph,m*T(0,0,.007)*S(.104,.104,.017),lacquer);
    s.b.put(ringGeo(.019,133,12),m*Rx(.5*PI)*S(.108),gold);
    crane(s.b,m*T(-.003,-.017,.061)*Ry(1.391)*Rz(-.119)*S(.104),.74+.076*sin(t*4),-.019,true,1,.137);
    s.lamp(point(m,V(-.089,.057,.131)),0xffc169,1.46,.73,3.67);
}
inline void scattered(Show&s,float t){
    Random r(15701);
    for(int i=0;i<1831;i++){
        float d=r.range(25,557);
        float x=r.range(-.53,.53)*d;
        if(fabs(x)<11.71&&d<87.)continue;
        if(fabs(x)<.173*d&&d<267.1&&i%6!=0)continue;
        float space=ss(d,79,134)*ss(d,576,346);
        float border=(.123+.169*space+.017*cos(d*.147+.7))*d;
        if(fabs(x)<border && d>78 && d<557)continue;
        if(d>119&&d<471&&fabs(x)<.29*d)continue;
        bool near=(d<100);
        auto p=V(x+.673*sin(t*.39+i),.023,631.-d+1.337*cos(i+t*.41));
        float scale=r.range(1.716,8.46);
        auto m=bob(p,s.t,s.w,r.f()*TAU,scale);
        float e=r.range(.137,.917)*flutter(s.t,i)*(.17+.83*ss(d,557,443));
        if(near&&fabs(x)<d*.37){
            s.b.add(lotusBody(1,i%5==0),m,e);
            s.b.put(pearl,m*T(0,.071,0)*S(.009,.031,.009),fire(0xffec8f,7*e));
        }else s.b.add(lotusBody(0,i%5==0),m,e);
        glow(s,point(m,Y*.083),scale*.174,0xff6713,e*.24);
    }
}
inline void banks(Show&s,float t){
    s.b.add(city::cityBanks(1),ident(),1.61);
    s.b.add(city::crossing(1),ident(),2.11);
    for(int i=-24;i<=24;i++){
        float x=6.1*i;
        float y=34.03+.33*cos(.46*i);
        auto m=T(x,y,14.83)*S(1.87);
        s.b.rod(V(x,42.16,14.83),V(x,y,14.83),.083,du::lacquer,pin);
        du::lampion(s,m,0,i%5?0:1,1.317,81+i,false);
        if(i%3==0)glow(s,V(x,45.,14.91),4.43,0xffac51,.37);
    }
    city::traffic(s,21.11+t);
    city::metro(s,191-24.71*t,-1,1,6,3.417);
    city::metro(s,-271+26.17*t,1,1,6,2.783);
    city::bankLights(s,21.11+t);
    auto& onshore=cached("posterCity",[&](Batch&b){town::highrises(b,1);});
    s.b.add(onshore,T(41,0,-183)*S(.761),1.41);
    s.b.add(onshore,T(-5,0,27)*Ry(PI)*S(.667),1.37);
    for(int j:{-1,1}){
        for(int k=0;k<7;k++){
            float z=173-116*k;
            float size=1.631+.89*rnd(k*19+7)+(k==1&&j<0?.859:0);
            float x=j*(k==0?141.13f:163.73f+17.317f*sinf(k*71+j));
            auto m=T(x,-.36,z)*Ry(-.43*j+.07*k)*S(size);
            s.b.add(du::pagoda((k*7+j+37)%4+4,1),m,1.43);
            s.b.add(du::pedestal(0),m*T(0,-5.31,0)*S(1.13),1.1);
        }
    }
}
inline const Rail& danceLine(){
    static const Rail r({
        V(231,292,-417),V(97,124,-231),V(-53,101,-181),V(-126,87,-117),V(-216,101,-113),
        V(-243,136,-121),V(-198,181,-71),V(-124,142,-63),V(-37,87,-31),V(76,68,-21),
        V(139,77,74),V(122,89,140),V(62,82,217),V(16,78,266),
        V(-116,81,251),V(-131,173,171),V(-21,71,137),V(111,81,361)
    },{13,21,31,19,13,23,13,16,9,9,14,15,14,9,7,11,13,11});
    return r;
}
inline void serpent(Show&s,float t){
    auto& r=danceLine();
    auto center=film::migration::knot(r,12);
    float lead=center+((t-10.)*13.91-154.*sq(ss(t,9.,2.71)))/r.length;
    longdeng::Dance d{r,17.113f,lead,13.321f+t*.341f,greatriver::trimBank(r,lead)-.16f};
    d.count=119;d.wave=.61;
    auto m=d.cranium(.084+.113*sin(2.13*t+.39),-.027,.047);
    d.play(s,m,1,1.471,.219+.14*sinf(t*2.31),.26,0,.69*film::hit(t,8.71,.137,.11),1,true);
    greatriver::sparks(s,d,d.time,1.31,13713,true);
}
inline void inscription(Show&s,float t){
    if(t<9.31)return;
    v3 fw=norm(s.target-s.eye),x=norm(cross(fw,Y)),y=norm(cross(x,fw));
    float z=25.31;
    auto base=basis(x,y,-fw,s.eye+z*(fw-.493f*y))*S(.02413*z);
    const float xs[]={-5.47,-3.83,-2.19,.41,2.09,3.77,5.45};
    for(int i=0;i<7;i++){
        float a=ss(t,9.43+.113*i,10.74+.113*i);
        if(a<.005)continue;
        float shine=1.917+.741*film::hit(t,11.3+.196*i,.57,.46);
        auto g=sculpt("inscription"+str(i));
        auto m=base*T(xs[i],.09-.41*(1-a),0)*S(.989*a,a,.611*a);
        s.b.put(g,m,Surface(0xffdfa9,.56,.14,shine));
    }
    auto y0=ss(t,10.119,10.94);
    if(y0>.001){
        s.b.put(cube,base*T(-.89,.057,0)*Rz(.7854)*S(.196*y0,.196*y0,.071*y0),fire(0xfdb861,1.637));
        for(float h:{-1.f,1.f}){
            s.b.put(cube,base*T(h*(6.83+.93*y0),.054,0)*S(2.27*y0,.033,.033),fire(0xf6c471,.93));
            s.b.put(cube,base*T(h*(6.83+2.13*y0),.054,0)*Rz(.7854)*S(.11*y0,.11*y0,.049),fire(0xfed696,1.317));
        }
    }
}
inline void freefall(Show&s,float t){
    // White folded wings entering both sides of the sky. A thin rim catches the fire below.
    for(int side:{-1,1}){
        static const Rail left({
            V(-71,31,476),V(-89,53,367),V(-147,107,217),V(-131,143,113),V(-114,169,37),
            V(-137,233,-13),V(-197,261,-64),V(-266,273,-167),V(-291,347,-236)
        },{5,9,11,13,19,16,13,21,19});
        static const Rail right({
            V(89,41,411),V(104,99,262),V(147,126,167),V(127,159,57),V(119,196,31),
            V(149,253,1),V(223,319,-91),V(297,439,-177),V(361,491,-276)
        },{9,11,19,21,13,17,19,17,23});
        auto& rail=side<0?left:right;
        Random r(side+634);
        for(int i=0;i<91;i++){
            float speed=r.range(.031,.076);
            float u=frac(r.f()+t*speed);
            auto k=rail(u);
            auto p=k.p+k.x*k.w*r.range(-1,1)+k.y*k.w*r.range(-.83,.91)+Y*(.81*sin(t*2.7+i));
            float size=r.range(1.481,5.73)*(i%6==0?1.37:1)*fade(u,.0,.19,.91,1);
            if(i%34==0)size*=1.737;
            // The four remaining random variates belong to this bird even if it is
            // still too small to see. Each following crane must keep its identity.
#if !defined(PRINT_FLOCK)
            if(size<.01){r.x+=4;continue;}
#else
            if(size<.01)continue;
#endif
            auto m=wings::pose(p,k.f,k.y,r.range(-.39,.34)+.19*cos(i+t*1.7),size);
            float a=TAU*(t*r.range(.717,1.461)+r.f());
            crane(s.b,m,.113+.791*sin(a)+.123*sin(a*2.+.761),.096*cos(a),false,0,r.range(.271,.963));
        }
    }
}
inline void world(Show&s,float t){
    float clock=12.73+(t-7.47)*.317;
    Return h(clock);
    h.lift-=.289;
    h.bow-=.026;
    h.hands=h.body*earth::tray(h.lift);
    h.gift=point(h.hands,V(.019*sin(clock*1.37),.361+.053*cos(3.37*clock),.073));
    // Two times of night share a river.
    benedictionSky(s,h);
    s.w.env=Q(CityNight,-.31,2.611,.41);
    s.w.haze=Q(.017,.061,.137,.000515);
    s.w.fog=Q(.00129,61,.137,0);
    s.w.film=Q(1.,.294,.716,.0054);
    s.w.key=Q(3.37,2.139,1.671,.931);
    s.w.bloom=Q(.201,.043,.289,.053);
    s.w.seaColor=Q(.003,.011,.029,1);
    s.w.water=Q(0,.691,.917,.061);
    s.w.ocean=Q(1.091,.646,.971,.533);
    s.w.grade=Q(.936,1.016,1.113,1.096);
    du::cloudBank(s,.00289,51.37,27.31,V(.026,.097,.193),.916);
    s.near=.061;
    auto m=bloom(s,t);
    camera(s,t,m);
    s.master=.394+.606*ss(t,0.,.514);
    s.shadow(V(0,251,-40),891,2371);
    word(s,t);
    inscription(s,t);
    freefall(s,t);
    quay::original(s,m,.83,2,true);
    s.lamp(point(m,V(-.131,.214,.231)),0xb2dbff,sq(bloomScale)*.044,2.13,29.33);
    s.lamp(point(m,V(.117,.141,.113)),0xff4121,sq(bloomScale)*.0087,3.11,21.71);
    groundMother(s,h,1,1.04);
    serpent(s,t);
    banks(s,t);
    scattered(s,t);
    // Small luminous grains move with the river wind. A shallow strip of water remains clear beneath the foil.
    Random sparks(82363);
    for(int i=0;i<3913;i++){
        float a=sparks.f()+t*sparks.range(.016,.076);
        float y=frac(a);
        float x=sparks.range(-1,1);
        float dist=sparks.range(37.61,367.91);
        if(abs(x)<.56&&dist<113.17&&i%7!=0)continue;
        auto p=V(x*.397*dist+1.71*sinf(i+t),ss(y,0.,1.)*dist*.51,631-dist);
        p+=V(1.713*cos(.29*t+i),.31*cos(t+i),.91*sin(1.37*t-i));
        float fadeY=fade(y,.0,.07,.71,.96);
        float enter=ss(p.y,.331,3.)*(.097+.91*ss(fabs(x),.47,1));
        float light=fadeY*enter*sparks.range(.291,3.13)*(.53+.46*sq(sinf(1.83*t+i)));
        float z=sparks.range(.00021,.00141)*dist;
        s.mote(p,z,lin(i%4?0xffc16b:0x76cfff)*light,1,3,V(.17*z,1.94*z,0));
        if(i%5==0)glow(s,p,z*5.61,0xff8314,.074*light);
    }
}
}
void stage(Show&s,float second){
    s.defaults();s.frame=floorf(second*24);s.shot=122;s.act=12;
    s.t=410.71+second*.39;s.dur=15.;s.local=second;s.u=sat(second/15);s.beat=second*1.6;
    beacon::world(s,second);
    s.shutter=.457;
}
