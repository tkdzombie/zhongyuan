// A single 32-beat shot. The camera follows periodic, curvature-continuous splines.
// Neither a dissolve nor duplicated frame 480 is needed when the projector loops.
#define CIRCULAR_TAKE
#include "confluence.mm"
namespace orbit {
using namespace newday;
using namespace meeting;
constexpr float D=20.f;
constexpr float nbeat=32;
template<class T> T cycle(float t,const array<T,16>& data){
    float b=t*(16/D);
    int k=floorf(b);float u=b-k,w=1.-u;
    return (data[(k+15)%16]*cu(w)+data[k%16]*(4-6*sq(u)+3*cu(u))+
        data[(k+1)%16]*(4-6*sq(w)+3*cu(w))+data[(k+2)%16]*cu(u))/6.f;
}
inline float hit(float t,float b,float w=.33f,float a=.086f){return film::hit(t*1.6,b,w,a);}
inline float angle(float t){return t*(TAU/D);}
inline Mat home(float t){
    float a=angle(t);
    return T(.61*sinf(2*a),.213+.046*sinf(11*a),500+.476*cosf(3*a))*
        Ry(.073+.083*sinf(a))*Rz(-.023+.042*sinf(4*a))*Rx(-.033*cosf(3*a+.76f))*S(73.1);
}
struct Lord{
    const Rail& r;
    float lead;
    longdeng::Dance d;
    Mat head;
    v3 nose,chin;
    static float station(const Rail&r,float time){
        // The front train of scales spans the shot once, returning behind the petal at the splice.
        float t=time>19.191f?time-D:time;
        float v=14.19f-t;
        float offset=v*19.7f+4.71f*sq(max(v,0.f))-.131f*cu(max(v-3.f,0.f));
        return film::migration::knot(r,17)+(12.3f-offset)/r.length;
    }
    Lord(float t):r(way()),lead(station(r,t)),d{r,24.87f,lead,19.134f+(t-14.19f)*.747f,greatriver::trimBank(r,lead)-.087f}{
        d.count=177;d.wave=.63;
        d.spin=-.107+.026*sin(angle(t)*2+.7);
        d.bank+=.154*sin(angle(t)*3+.7);
        float turn=-.097+.159*sin(t*1.371+.71)-.156*ss(t,12.,15.5);
        head=d.cranium(turn,.097+.071*cos(t*1.57),.057-.123*sinf(t*1.73));
        nose=point(head,V(0,.231,1.03));
        chin=point(head,V(0,-.21,.71));
    }
    void draw(Show&s,float t){
        float b=t*1.6;
        float roar=film::throb(b,{6.f,10.f,13.5f,16.f,19.f,20.f,24.f,27.f},.831,.291);
        float eye=film::throb(b,{7.37f,14.61f,21.71f,26.37f},.111,.087);
        float heat=.67*roar+.31*ss(b,8.,18.)+.17;
        d.play(s,head,2,1.148+heat*.193,.18+.31*roar+.031*sinf(t*3.71),heat,.061*cos(t*1.37),eye,1,true);
        greatriver::sparks(s,d,d.time,.713+.417*roar,8927,true);
    }
};
void lens(Show&s,float t,const Lord&l,Mat flower,const Return& h){
    static const array<v3,16> curve={
        V(-6.43,14.37,520.4), V(-13.31,14.1,521.73),
        V(-27.61,14.43,526.71),V(-53.61,19.31,538.3),
        V(31.17,43.71,336.7),V(31.17,207.71,-61.31),
        V(23.317,264.7,99.13),V(47.361,141.71,404.6),
        V(-29.317,67.71,369.3),V(-154.11,123.67,381.71),
        V(-67.11,23.13,607.31),V(6.41,12.13,634.71),
        V(9.31,13.36,642.71),V(41.61,21.17,627.2),
        V(34.91,19.816,545.13),V(2.19,14.217,521.87)};
    auto p=cycle(t,curve);
    auto bird=point(quay::cranePose(flower),V(.083,.171,-.047));
    // Each control is an aim vector and a roll angle. The near bird keeps its real focal distance.
    static const array<v3,16> controls={
        V(.047,-.33,-1),V(.41,-.22,-1),V(.631,-.071,-1),V(.73,.166,-1),
        V(.131,.477,-1),V(-.086,.811,-1),V(-.103,.273,-1),V(-.52,-.87,-1),
        V(-.517,-.181,-1),V(-.093,.089,-1),V(.12,.314,-1),V(-.021,.216,-1),
        V(-.016,.213,-1),V(-.091,.216,-1),V(-.467,-.053,-1),V(-.57,-.191,-1)};
    static const array<v3,16> optics={
        V(49,1.9,.161),V(59,7.1,.166),V(73,8.6,.149),V(86,-14.17,.031),
        V(97,-23,.057),V(61,8.37,.143),V(45.7,11.17,.183),V(87,-22.19,.154),
        V(86,-9.41,.137),V(71,11.31,.103),V(88,7.81,.14),V(74.7,-1.71,.043),
        V(72.37,1.71,.051),V(76,-2.91,.069),V(69,-11.73,.071),V(56,-4.71,.146)};
    auto c=cycle(t,optics);
    auto f=norm(cycle(t,controls));
    float near=1-fade(t,1.61,3.77,16.37,18.54);
    float take=fade(t,8.078,8.973,11.17,12.973);
    f=norm(mix(f,norm(l.nose-p),.917*take));
    f=norm(mix(f,norm(bird-p+V(1.3f,.11f,0)),near));
    float focus=mix(mix(691.f,len(l.nose-p),take),len(bird-p),near);
    s.look(p,p+f*focus,c.x,c.y,focus,c.z);
    s.near=.083;
}
void weather(Show&s,float t,const Return&h){
    benedictionSky(s,h);
    float a=angle(t);
    float near=1-fade(t,1.93,3.87,16.39,18.27);
    float night=fade(t,2.93,4.91,9.37,12.97);
    float tide=film::throb(t*1.6,{7.97f,9.5f,12.f,15.98f,18.f,19.47f,20.f},.391,.083);
    s.w.env=Q(CityNight,-.31,2.611,.69+.226*night);
    s.w.haze=Q(.017,.057,.137,.000383+.00027*night+.00147*near);
    s.w.fog=Q(.00103+.00071*night,61,.137,0);
    s.w.film=Q(1.,.296,.711,.0046);
    s.w.key=Q(1.813-1.16*night,1.937-.86*night,2.416,.891+.09*tide-.201*near);
    s.w.storm.x=.121*night*tide;
    s.w.bloom=Q(.221+.043*tide,.057,.317,.067);
    s.w.seaColor=Q(.003,.011,.029,1);
    // The shutter never sees the surface during the zenith turn. Reset the wave phase there.
    float wave=412.817f+t-D*ss(t,5.491f,7.471f);
    s.w.water=Q(0,.691,.917f*wave/s.t,.061);
    s.w.ocean=Q(1.091,.646,.971,.533);
    s.w.grade=Q(.941,1.007,1.117,1.107);
    du::cloudBank(s,.00349+.00271*night,209.+17*sinf(2*a),36.31,V(.011,.104,.283),1.013);
    s.master=1.;s.shadow(V(0,231,-41),947,2671);
    s.shutter=.429;
}
void light(Show&s,float t,Mat m){
    float size=73.1;
    float near=1-fade(t,2.43,3.973,16.47,18.31);
    float energy=.93-.217*near+.37*hit(t,4.)+.21*hit(t,28.);
    quay::original(s,m,energy,2,true,.39*hit(t,3.91)+.26*hit(t,28.,.81,.431));
    s.lamp(point(m,V(-.131,.214,.231)),0xb2dbff,sq(size)*.051,2.13,37.33);
    s.lamp(point(m,V(.117,.141,.113)),0xff5121,sq(size)*.0147,3.11,26.71);
    {
        s.lamp(point(m,V(-.073,.168,-.11)),0xffb358,sq(size)*.047*near,2.17,34.71);
        s.lamp(point(m,V(.017,.147,.233)),0xffedb1,sq(size)*.007*near,2.71,27.61);
    }
    Random r(6150);
    for(int a=0;a<1513;a++){
        float d=r.range(75,585);
        float z=631-d,off=r.range(-.74,.74)*d;
        if(fabs(off)>196||len(V(off,0,d-131))<22)continue;
        if(fabs(off/d)<.067&&d<211)continue;
        float sc=powf(r.f(),2)*6.7+2.17;
        float power=r.range(.09,.78)*ss(d,643,260);
        auto loc=bob(V(off,.041,z),s.t,s.w,r.f()*TAU,sc);
        s.b.add(lotusBody(d<181?1:0,a%7==0),loc,power);
        s.b.put(pearl,loc*T(0,.071,0)*S(.009,.031,.009),fire(0xffec8f,8*power));
        glow(s,point(loc,Y*.083),sc*.186,0xff7117,power*.24);
    }
}
void take(Show&s,float second){
    auto t=second-D*floorf(second/D);
    s.defaults();s.frame=floorf(t*24);s.act=12;s.shot=124;
    float a=angle(t);
    float y=13.16+.41*sinf(a+.29)+.193*cos(2*a-.17)+.253*ss(t,10.11,12.57)*ss(t,17.,15.97);
    s.t=412.811+1.481*sinf(2*a)+.064*sinf(4*a-.39);
    s.local=t;s.beat=t*1.6;s.u=t/D;
    Return h(y);
    h.lift-=.297+.133*sin(a*2-.531);h.bow-=.046-.077*cos(a*2-.71);
    h.angle+=.047*sin(a+.631);h.wind+=.17*cos(2*a+.13);
    h.hands=h.body*earth::tray(h.lift);
    h.gift=point(h.hands,V(.019*sin(y*1.37),.361+.053*cos(3.37*y),.073));
    float distant=t>19.191f?t-D:t;
    Lord l(distant);auto m=home(t);
    weather(s,t,h);
    lens(s,t,l,m,h);
    light(s,t,m);
    groundMother(s,h,1,1.217);
    for(int j:{-1,1}){
        float level=film::throb(t*1.6,j>0?std::initializer_list<float>{7.97f,9.5f,15.98f,18.f,20.f}:std::initializer_list<float>{8.33f,12.f,15.88f,19.47f},.371,.067);
        s.lamp(V(313*j,273,-177),0x65ccff,(.156+level)*268731,41,583);
        if(level>.017)film::bolt(s,V(327*j,297,-117),V(181*j,137.,-121),752+j,level*1.13,.31,0x81eeff,6);
    }
    courts(s,4);
    for(int j:{-1,1})for(int k=0;k<8;k++){
        auto base=T(j*(317+39*k),756+5*k,-411-k*86)*Ry(-j*.397)*Rz(PI);
        du::crag(s.b,base*T(0,-271,0)*S(59,283,63),177+k+j*3,1,false,.641);
        du::invocation(s.b,base*T(-31*j,3,49),7.17,89+39*rnd(k+71),k%3,k+j*3+71,1,.67);
    }
    // The dragon climbs out of the river's reflected field, too. A soft, out-of-focus
    // reflection is still visible in the macro, even with its source above the lens.
    float dawn=fade(t,.36,2.273,17.664,19.061);
    auto climb=T(0,1573.f*sq(1.f-dawn),0);
    Show flight;
    threshold::secondary(flight,s,climb);
    l.draw(flight,distant);
    beacon::freefall(flight,distant);
    threshold::anchor(s,flight,climb,dawn,1,32);
    beacon::banks(s,16.64f+t-D*ss(t,5.713,7.381));
    // Lanterns are heavier than the lighter sparks. An integer number of lift cycles closes the frame.
    for(int k=0;k<4727;k++){
        Random wind(91377+97*k);
        bool lantern=k<771;
        float phase=TAU*wind.f();
        float drift=frac(wind.f()+t/D*(lantern?1:(k%3)+1));
        float amp=fade(drift,0,.103,.794,1);
        float turn=phase+2*a+drift*TAU;
        v3 p=V(wind.range(-301,301),7+drift*(lantern?143:261),wind.range(-191,467));
        p+=V(5.3*sinf(turn)+3.19*cosf(phase+3*a),.931*sinf(3*a+phase),4.81*cosf(turn));
        float depth=len(s.eye-p);
        float m=ss(depth,7.,24.);
        if(m<=0)continue;
        if(lantern){
            float w=wind.range(.37,1.86)*amp*(.94+.106*sin(6*a+phase))*m;
            auto pose=T(p)*Rz(.196*sin(3*a+phase))*Rx(.137*cos(3*a+phase))*Ry(phase+a);
            if(w<.017)continue;
            float e=wind.range(.617,1.79);
            s.b.put(pin,pose*S(.346*w,.915*w,.346*w),(k%7?du::wick:du::pallid).emit(2.731*e).seedAt(phase));
            glow(s,p,w*2.13,k%7?0xff4117:0xffba66,e*.283);
            glow(s,p,w*5.13,0xff3713,e*.073);
        }else{
            float size=wind.range(.013,.091)*m;
            float e=amp*(.91+.41*sin(phase+13*a))*wind.range(.57,1.93);
            s.mote(p,size,mix(V(1,.32,.071),V(1,.054,.013),drift)*e,1,3,V(.083*cos(turn),.39,.13*sin(turn)));
            if(k%8==0)glow(s,p,size*9.47,0xff3a04,e*.14);
        }
    }
    if(getenv("FLIGHTLOG")){
        auto k=l.r(l.lead);
        auto p=l.nose;
        float d=100000;int closest=-1;
        for(int c=0;c<l.d.count;++c){
            float q=len(point(l.d.bone(c*.412f))-s.eye);
            if(q<d){d=q;closest=c;}
        }
        fprintf(stderr,"P %.3f  eye %6.1f %6.1f %6.1f | tip %6.1f %6.1f %6.1f | look %5.1f | nearest %.1f %d\n",t,s.eye.x,s.eye.y,s.eye.z,p.x,p.y,p.z,len(p-s.eye),d,closest);
    }
}
}
void stage(Show&s,float t){orbit::take(s,t);}
#include "../render/main.mm"
