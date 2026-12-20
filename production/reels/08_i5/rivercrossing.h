#pragma once
#include "runninggear.h"
namespace film {
namespace mountain {
using namespace city;
void air(Show&s,int j){
    night(s,1.047,.864);
    s.w.grade=Q(.967,1.013,1.048,1.03);
    s.w.key=Q(.337,.54,.815,1.061);
    s.w.haze=Q(.026,.057,.093,.002217);
    s.w.fog=Q(.00215,49,.591,6);
    s.w.dome=Q(.107,.163,.253,0);
    s.w.soil=Q(.047,.053,.071,0);
    s.w.bloom=Q(.342,.105,.39,.143);
    s.w.custom[4]=Q(1.346,2.831,0,.00431);
    s.w.custom[2].x=.756;
    s.near=.063;
    s.shutter=.487;
    moon(s,.321,.237,.0221,0xffeece,2.07);
    if(j==0)moon(s,PI-.197,.234,.024,0xfff5d4,2.63);
}
void outgoing(Show&s){
    float u=s.u,t=s.local;
    float a=ss(u,.067,.661);
    v3 cam=path({V(-7.61,39.871,-.267),V(-7.544,40.041,-5.319),V(-7.26,40.157,-12.321),V(-5.317,38.67,-23.33),V(3.616,35.31,-47.13),V(21.14,36.07,-81.3),V(62,47.33,-141.8),V(119,65.61,-207.13),V(147.27,77.611,-257.431),V(165.18,81.631,-299.61)},coast(u,.604));
    v3 target=path({V(-7.341,39.784,2.81),V(-6.671,39.819,2.81),V(-4.374,39.513,2.81),V(3.131,40.89,2.81),V(23.641,46.831,2.81),V(51.19,48.39,2.81),V(14.61,52.389,2.81),V(-36.27,56.9,2.81)},coast(u,.684));
    float ramp=ss(u,.047,.66);
    s.look(cam,target,78.3-12.71*ramp,-14.61*sq(1-u)+15.613*sin(PI*u),max(1.f,len(target-cam)-1.62f),.0136);
    s.shadow(mix(V(-6,40,0),V(-22,68,1),a),51+303*a);
    citySet(s,0,s.t,false,1);
    metro(s,-2.814+36.63*t,1,1);
    if(u>.36)metro(s,334.713-33.6*t,-1,0);
    s.w.fog=Q(.00171,47,.54,3);
    s.w.haze.w=.00123;
    s.w.custom[4].y=.711+4*a;
    rainIn(s,4011,-1.44,.51*ss(u,.214,.411),1.09,23.67);
    vibration(s,.153+.73*sq(1-u),.74,.63);
    s.shutter=.634-.217*u;
}
void pierce(Show&s){
    float u=s.u,t=s.local;
    v3 eye=path({V(-369,202,181),V(-342,193,175.1),V(-306,172.31,168.731),V(-281,155.061,172.617),V(-257,144.13,183.397),V(-212,127.61,171.37),V(-171,107,137),V(-129,89,95),V(-94,66,52)},drift(u));
    v3 aim=path({V(-314,187,169),V(-291,163,171),V(-258,143.74,178),V(-218.61,130.17,152.17),V(-132.117,74.841,36.317),V(-77.33,56.337,.07),V(-73.37,43.66,-.63),V(-47.63,39.74,-.63),V(-41.438,39.47,2.17)},drift(u));
    float b=14.617*sin(PI*u*2.17+.231)-7.3;
    s.look(eye,aim,84.419+6.723*sin(PI*u)-14.77*ss(u,.66,1.1),b);
    s.shadow(eye+norm(aim-eye)*49.f,137);
    s.w.haze.w=.001674;
    s.w.fog=Q(.00221,11,.52,33);
    s.w.custom[4].y=3.7;
    s.w.storm.x=.171*throb(s.beat,{10.831f,11.16f},.474f,.083f);
    citySet(s,-133-28*(s.dur-t),s.t,true,1);
    rainIn(s,3861,-2.5,.391,1,26);
    s.shutter=.491;
}
void tunnel(Show&s){
    float u=s.u,t=s.local;
    float train=-133+28*t;
    float gap=path({V(72,0,0),V(54,0,0),V(27.36,0,0),V(8.171,0,0),V(-2.717,0,0),V(-9.571,0,0),V(-12.916,0,0),V(-16.27,0,0)},drift(u)).x;
    v3 eye=V(train+gap,40.717-2.17*ss(u,.091,.87),5.891-.788*sin(PI*u));
    v3 target=V(eye.x-mix(31.f,4.3f,ss(u,.211,.93)),39.474-.91*ss(u,.61,.99),2.73);
    s.look(eye,target,65.8+8.36*sin(PI*u),-4.37*cos(u*TAU),max(3.37f,gap-1.79f),.019);
    s.shadow(V(eye.x,39,2.17),55);
    citySet(s,train,s.t,true,1);
    s.w.fog=Q(.00517,18,.49,39);
    s.w.custom[4].y=.673;
    rainIn(s,2702,-2.35,.41,1.1,18);
    s.shutter=.53;
    vibration(s,.437+.817*pulse(u,.481,.231),.76,.69);
}
void rotor(Show&s){
    using namespace city::brake;
    float u=s.u,q=drift(u),t=s.local;
    s.water=false;
    float x=28*t-34;
    v3 p=V(x,37.345,3.44);
    v3 eye=p+path({V(1.829,.531,1.517),V(1.338,.423,.992),V(.394,.241,1.137),V(-.29,.169,.973),V(-.437,.109,.628),V(-.301,.083,.461)},q);
    v3 target=p+V(.133-.346*ss(u,.33,.871),.349-.287*ss(u,.031,.869),.047);
    s.look(eye,target,65.17+3.7*sin(PI*u),2.41-11.67*q,len(eye-target),.00773);
    s.near=.00911;
    s.shadow(p+Y*.26f,4.74,8.18);
    s.w.custom[4]=Q(1.74,.214,0,.0134);
    s.w.dome=Q(.133,.19,.261,0);
    s.w.soil=Q(.079,.093,.107,0);
    s.w.bloom=Q(.31,.088,.431,.169);
    s.w.fog=Q(.0156,10,.309,37);
    s.w.key.w=1.341;
    float strength=throb(s.beat,{25.23f,26.f,26.44f,27.46f},.176,.092);
    s.lamp(p+V(-.71,.61,.95),0xff9953,.647,.137,4.24);
    s.lamp(p+V(.41,.291,1.321),0x9fc7f8,.618+.411*cos(x*.91),.29,3.73);
    s.lamp(p+V(.241,-.067,-.39),0x66bdff,.17,.14,2.91);
    s.cone(0,0,p+V(0,.336,0),1.26,.074,.13);
    s.b.add(crossing(1));
    s.b.add(railBase());
    railLight(s,x);
    wheelSet(s,x+5.54,t,28);
    spray(s,p+V(0,.024,.061),t,28,.047+1.37*strength,231);
    spray(s,p+V(-1.64,.024,.061),t,28,.013+.94*strength,1611);
    s.shutter=.389;
    vibration(s,.847+.61*strength,1.36,1.16);
}
void lyre(Show&s){
    float u=s.u,t=s.local,v=drift(u);
    v3 eye=path({V(18,49.671,17.636),V(-19.88,54.114,16.133),V(-71.846,69.436,15.131),V(-120,113.22,17),V(-148.734,152.74,22.61),V(-171.31,164,44.37),V(-172.31,134.64,77),V(-164.61,85.81,118),V(-172.936,53.77,145)},v);
    v3 focus=path({V(-61.743,52.541,5.761),V(-124.61,61,5.183),V(-173,91.17,3.61),V(-172.816,115.29,-7.76),V(-151,117.977,-1.61),V(-111.41,74.11,-31.91),V(-119.11,37,0),V(-149,13.37,65.23),V(-203,4.13,124)},v);
    float bank=9.63+23.31*sin(PI*2.31*v)-9.16*ss(v,.63,1);
    s.look(eye,focus,81.76+9.47*sin(PI*v),bank);
    s.shadow(V(-106,61,41),219);
    citySet(s,77+28*t,s.t,true,1);
    rainIn(s,4184,-2.67,.521,1.2,27.1);
    s.w.haze.w=.001474;
    s.shutter=.443;
    microSway(s,.683);
}
void cross(Show&s,int j){
    air(s,j);
    if(j==0)outgoing(s);
    if(j==1)pierce(s);
    if(j==2)tunnel(s);
    if(j==3)rotor(s);
    if(j==4)lyre(s);
}
}
}
