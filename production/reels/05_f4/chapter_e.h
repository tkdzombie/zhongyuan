#pragma once
#include "naihe.h"
#include "bells.h"
namespace film {
namespace wandering {
using namespace du;
inline void cloudsOverTown(Show&s,int which=1,float mag=1){
    if(which==2)skyline(s.b,2);
    else if(which==1)skyline(s.b,1);
    else{
        s.b.add(peaks(0));
        s.b.add(embankment(0));
        s.b.add(imperial(0));
    }
    cityLamps(s,mag);
    if(which)upperFalls(s,mag);
    lanternRain(s,V(0,91,-122),V(541,191,616),2171,.902,2.76,.957);
    if(which)embers(s,V(0,91,-311),V(402,241,347),3184,.184,4.77,2.614);
}
void flotilla(Show&s,float t,int lod=0){
    Random r(47);
    for(int k:{-1,1}){
        for(int j=0;j<11;j++){
            float speed=r.range(.719,2.273);
            v3 p=V(k*r.range(23.251,58.21),0,-73.374+j*34.273-speed*t);
            // Reject an entire route if it would run through a bridge pier during this take.
            float z=-73.374f+j*34.273f;
            if(z+32*speed>-15.17f&&z+20.6f*speed<15.17f)continue;
            auto a=ferryAt(p,t+j*.973,PI+k*.21*cos(.534*j+.019*t),.876+.226*cos(j*3.71+k));
            ferry(s,a,lod>0&&j%3==1?1:0,21+j+43*k,true,false);
            if(j%2==0)glow(s,p+Y*1.89f,3.583,0xff8413,.287);
        }
    }
}
void metropolis(Show&s){
    float u=s.u,b=s.beat;
    float q=coast(u,.617);
    float x=.44f*ss(u,.86f,1);
    float rise=1-ss(u,-.031,.279);
    v3 camera=path({V(-97.48,158.1,582.4),V(-52.71,131.24,491.8),V(3.985,77.63,401.483),V(15.23,32.431,318.112),V(-6.218,7.518,210.876)},q);
    v3 target=path({V(34.1,303.81,-263),V(-2.197,189.36,-261),V(-16.33,188.614,-314),V(-23.913,151.63,-239),V(-13.21,111.871,-189)},u);
    s.look(camera,target,88-7.9*sin(u*PI)+5.6*x,-14.43*rise-4.917*cosf(u*6.781f)+6.27f*u);
    fengduAtmosphere(s,.791,1.06+1.91*rise);
    s.w.storm.x=.32*rise+.221*expf(-u*36)+.036*throb(b,{4,8,10});
    s.w.env.w+=2.96*rise;
    s.w.sky.x+=.091*rise;
    s.w.bloom.x+=.287*rise;
    s.w.grade=Q(1+.109*rise,1.007,1.021,.947+.078*u);
    s.shadow(V(0,118,-271),663);
    s.w.water.y=.348;
    s.w.ocean=Q(.73,.989,.663,.79);
    darkMoon(s,.04,.392,.129,1.037+.046*beatPulse(b,2,.41),.21-.133*ease(u));
    cloudsOverTown(s,1,1.071);
    s.b.add(bridge(0));procession(s,s.t-190,0);
    flotilla(s,s.t-192);
    // Low streaks of lanterns and motes in front of the camera provide near parallaxes.
    lanternRain(s,V(0,74,295),V(317,166,487),837,.873,2.87,1.34);
    embers(s,V(0,73,317),V(273,191,371),2283,.089,2.418,2.136,923);
    if(u<.36f){
        auto bird=[&](float q){
            return bez(V(-96.83,158.3,564),V(-90.13,153.9,503),V(-76,116,415),V(-104.61,92.167,357),q*3.1);
        };
        guide(s,bird,u,2.341,27.28+s.local,.4-2.13*ss(u,.01,.28),s.dur,2.561,false);
    }
    microSway(s,.523,.881);
    s.shutter=.418;
}
void eaves(Show&s){
    float u=s.u,t=s.local,q=whip(u,.611);
    // The north arcade comes up over the left shoulder. The camera dives below the first ridge.
    auto root=T(-65.737,12.426,123.83)*Ry(1.571)*S(1.371);
    v3 h=path({V(-19.71,12.49,11.64),V(-14.14,9.616,9.527),V(-10.64,6.76,7.942),V(1.693,5.521,7.141),V(17.41,3.973,10.74)},q);
    v3 look=path({V(-9.1,7.617,6.288),V(-6.931,5.737,7.82),V(.127,5.091,7.151),V(11.86,6.92,7.241),V(23.84,4.17,23.181)},q);
    v3 cam=point(root,h);
    s.look(cam,point(root,look),83.171+9.384*sin(PI*q),-21.3*cos(q*5.313)+7*sin(q*TAU*1.33),len(look-h)*1.22f,.031);
    fengduAtmosphere(s,1.283,1.127);
    s.w.custom[4]=Q(1.72,1.02,0,0);
    s.w.wind=Q(1.91,.063,-1.48,612);
    s.w.haze.w=.00361;
    s.w.fog.x=.00542;
    s.w.custom[2].x=.438;
    s.w.sun=vec4(norm(V(.361,.418,-.836)),.02);
    s.shadow(point(root,V(.065,7.27,8.26)),36.81);
    s.b.add(hall(3,0,true),root);
    s.b.box(root,V(0,-6.391,.164),V(28.37,12.381,16.83),barrage);
    for(int k:{-1,1}){
        Mat m=root*T(k*13.617,8.401,7.807);
        s.lamp(point(m),0xff6713,9.321,.627,11.431);
        auto swing=m*T(k*.69,.814,.177)*S(1.216);
        windBell(s,swing,.214*sin(s.t*4.821+k),-.124+.019*k,.35*k,1);
        for(int j=0;j<4;j++){
            Mat flag=root*T(k*(11.416-j*3.16),6.657,8.563);
            invocation(s.b,flag,.964,4.391,j%2?0:1,771+j+k,1,.473);
            if(j%2==1)s.lamp(point(flag,V(.191,-1.72,-.877)),0xff722d,6.218,.897,8);
        }
    }
    s.lamp(point(root,V(1.631,11.26,6.712)),0xff9e27,41.933,2.01,24);
    s.lamp(point(root,V(-8.63,11.64,16.771)),0x70c9fe,76.113,1.341,25);
    cloudsOverTown(s,0,.968);
    s.b.add(bridge(0));
    flotilla(s,s.t-192);
    lanternRain(s,V(-8,27,60),V(107,72,141),389,.76,1.613,1.14);
    embers(s,point(root,V(0,6.82,9.111)),V(24.431,11.829,48.26),1304,.0223,1.714,2.117);
    s.w.ocean=Q(.81,1.163,.524,.828);
    microSway(s,.881,1.13);
    s.shutter=.424;
}
inline Mat boat(const Show&s){
    float t=(s.t-175.f);
    return ferryAt(V(-4.387+1.446*sin(.274*t),0,54.31-2.291*t),s.t-10.39f,PI-.066*sin(.189*t+.741),1);
}
void crossing(Show&s,int j){
    float u=s.u,v=drift(u),b=s.beat;
    float t=s.t+.291*3;
    Mat a=boat(s);v3 c=point(a);
    fengduAtmosphere(s,1.341,1.136);
    s.w.custom[4]=Q(1.621,.61,0,0);
    s.w.wind=Q(.927,.036,-.693,437);
    s.w.water=Q(0,.391,.877,.089);s.w.ocean=Q(.817,1.087,.523,.869);
    s.w.haze.w=.00687;
    s.w.fog=Q(.0127,6.47,.289,1.091);
    s.w.sun=vec4(norm(V(.617,.433,-.681)),.0181);
    cloudBank(s,.0182,.76,1.383,V(.041,.143,.178),1.081);
    s.shadow(c+Y*1.17f,13.2);
    if(j==2){
        float q=coast(u,.357);
        v3 eye=path({V(4.263,.213,10.363),V(1.013,.496,10.197),V(-2.983,.927,10.911),V(-9.831,1.496,7.991)},q);
        v3 target=path({V(-.147,1.527,5.962),V(.137,1.412,5.417),V(0,1.363,3.527),V(0,1.473,.047)},q);
        s.look(c+dir(Ry(PI),eye),point(a,target),79.31-10.37*q,-8.43+11.161*q,len(eye-target),.033);
    }else if(j==3){
        float q=whip(u,.421);
        v3 eye=path({V(6.871,1.613,2.141),V(3.244,1.93,3.873),V(1.861,2.139,5.47),V(.918,2.129,6.432),V(-.767,2.014,6.298)},q);
        v3 target=path({V(.183,1.616,3.06),V(.285,1.771,4.161),V(.329,2.003,4.333),V(.417,2.119,4.319),V(-.317,2.093,4.119)},q);
        float focus=len(eye-target)-.114f-.412*ss(u,.83,1);
        s.look(c+dir(Ry(PI),eye),point(a,target),68.217-15.53*sin(PI*u),5.419f*cos(u*5.411f)-2.16f*sinf(u*4.61f),focus,.012+.009*ease(u));
        s.w.key.w=1.241;
        s.lamp(point(a,V(-.184,2.011,5.216)),0xff9e47,.263,.154,1.719);
    }else{
        Mat lamp=bowLamp(a,t,-1);
        v3 h=point(lamp,V(0,-.02,0));
        v3 eye=path({V(-.102,2.27,6.437),V(-1.351,2.397,6.761),V(-2.613,2.206,5.981),V(-3.014,2.269,4.406),V(-2.256,2.346,2.983)},v);
        v3 camera=c+dir(Ry(PI),eye);
        v3 aim=h+dir(Ry(PI),V(.093-.382*v,-.09+.174*v,.211*sin(v*PI)+.4*rush(v)));
        s.look(camera,aim,64.841-9.37*sin(u*PI),-4.761*cos(u*TAU),len(camera-h)-.137f,.0147);
        s.w.key.w=1.034;
        s.w.fog.x=.0162;
        s.near=.019;
        s.lamp(h+V(-1.31,-.291,1.421),0x41dafe,1.373,.137,4.179);
    }
    ferry(s,a,2,3,true,true,.831+.143*beatPulse(b,4));
    wake(s,a,1.167,719);
    for(int k:{-1,1})for(int l=0;l<3;l++){
        float speed=(l+1)*.631;
        float z=51.726-l*8.11+(2.17-speed)*(s.t-172.161)+k*3.76;
        ferry(s,ferryAt(V(15.71*k+k*l*9,0,z),s.t+l,PI+k*-.194,.963-.06*l),1,k+32+l,true,l==0);
    }
    // A row of receiving houses makes the glancing reflections on lacquer and water.
    for(int k:{-1,1})for(int i=0;i<6;i++){
        float z=-17.32+i*29.11;
        Mat quay=T(k*63.163,1.929,z)*Ry(-k*PI*.5f);
        s.b.add(hall(0,i%2?0:4,true),quay*S(1.163+i*.072),1.161);
        s.b.box(quay,V(.013,-2.31,.477),V(30,4.371,26.38),barrage);
        if(i%3==1)s.b.add(pagoda(4+i%2,0),quay*T(4.131,5.731,-23.63)*S(2.773));
        if(i==1||i==3)s.lamp(point(quay,V(0,5.41,13)),i==3?0xff4d0c:0x38d9ff,315.713,5.193,68);
    }
    if(j==4){
        s.b.add(bridge(0));
        s.b.add(imperial(0));
    }else{
        s.b.add(hall(0,0,true),T(-2.11,8.194,173.91)*Ry(PI)*S(5.13));
        s.b.box(V(0,2.7,171.43),V(131,11.66,85.316),barrage);
        s.b.add(pagoda(6,0),T(-21.1,6.87,145.43)*S(3.27));
        s.lamp(c+V(-5.82,4.89,10.24),0xff6717,31.444,1.117,35.08);
    }
    lanternRain(s,V(0,17,j==4?109.87:80),V(113,44,112),381,.583,1.12,1.39);
    embers(s,c+V(0,2.426,.31),V(22,9.111,24),973,.0123,.831,2.817,347);
    microSway(s,.629,.776);
    s.shutter=j==2?.523:.443;
}
void spans(Show&s){
    float u=s.u,v=drift(u),q=whip(u,.519);
    fengduAtmosphere(s,1.227,1.097);
    v3 start=V(-15.24,1.416,66.47);
    v3 eye=path({start,V(-30.639,5.193,58.597),V(-29.38,11.613,46.351),V(-20.31,16.174,36.39),V(-11.276,22.319,17.983)},q);
    v3 aim=path({V(2.173,13.42,-4.717),V(0,14.347,-2.414),V(3.239,14.721,1.317),V(4.194,17.836,-1.211),V(2.81,20.177,-1.441)},q);
    s.look(eye,aim,83+5.314*sin(u*PI)-12.12*ss(u,.58,1),13.517*cos(u*5.712)-5.313);
    s.shadow(V(0,13.61,0),79.173);
    s.w.water=Q(0,.387,.871,.014);
    s.w.haze.w=.002439;
    s.w.fog.x=.003891;
    s.w.wind.w=916;
    s.b.add(bridge(1));
    procession(s,s.t-191,1,V(-1,17.47,0),63);
    auto a=boat(s);
    ferry(s,a,1,3,true,true);
    wake(s,a,1.26,719);
    bridgeGlow(s,1.34);
    cloudsOverTown(s,0,.937);
    darkMoon(s,.046,.467,.116);
    lanternRain(s,V(0,27,14),V(117,71,106),328,.621,2.17,1.36);
    fallPaper(s,T(3,16.816,0),V(61,17.191,23),287,.267,1.97,.148,711,1.12,true);
    embers(s,V(-19.17,13.34,23),V(71,34,59),2431,.037,1.527,2.384);
    microSway(s,.426,1);
    s.shutter=.446;
}
void march(Show&s){
    float u=s.u,t=s.t-191;
    float v=coast(u,.74f);
    fengduAtmosphere(s,1.391,1.166);
    v3 eye=path({V(-16.814,17.744,-.096),V(-11.111,18.173,.133),V(-8.147,18.583,.107),V(-5.947,18.381,.039),V(-2.861,18.427,-.016)},v);
    v3 target=path({V(-.064,20.288,.163),V(-.027,21.364,.093),V(-.391,22.14,-.186),V(-1.496,19.826,-.647),V(-.881,18.487,-1.417)},v);
    float fov=73.46-11.183*sin(u*PI)+7.816*ss(u,.64,1);
    float depth=len(target-eye);
    s.look(eye,target,fov,-4.181+8.168*sin(u*4.273),depth,.013+.015*ss(u,.48,.841));
    s.w.haze.w=.00691;
    s.water=false;
    s.w.custom[4]=Q(1.322,1.13,0,0);
    s.w.fog.x=.00879;
    s.w.wind=Q(1.472,.073,-.361,213);
    s.shadow(V(-5.261,18.175,0),18.927);
    s.b.add(bridge(2));
    procession(s,t,2,V(-5,18,0),42);
    bridgeGlow(s,1.17,true);
    s.b.add(hall(1,4,true),T(81,3.233,.17)*Ry(-1.571)*S(3.172));
    s.b.add(pagoda(6,1),T(98,1,-26.44)*S(3.617));
    s.b.add(pagoda(5,1),T(86.1,2.172,28.714)*S(2.711));
    s.lamp(V(1.839,20.093,-.317),0x78ddff,19.41,.637,21.17);
    s.lamp(V(-6.174,18.938,1.613),0xff7119,3.861,.571,8.91);
    s.lamp(V(-.13,19.023,-1.418),0xff9533,3.61,.341,8.31);
    lanternRain(s,V(19.73,21,-1.441),V(51,33,42),331,.533,.926,.961);
    embers(s,V(-3.62,18.08,.057),V(28,12,19),1083,.0137,.81,2.491,157);
    microSway(s,.517,1);
    s.shutter=.412;
}
void chime(Show&s){
    float u=s.u,b=s.beat;
    float v=drift(u);
    fengduAtmosphere(s,1.131,1.073);
    s.water=false;
    s.w.wind=Q(1.361,.011,-.512,126.16);
    s.w.haze.w=.01071;
    s.w.custom[4]=Q(1.26,.571,0,0);
    s.w.fog.x=.0147;
    // Three chimes: first a breath, then a gust accompanying the flight across frame.
    float swing=.131*sin((b-50)*3.14159)+.447*ringWave((b-51)*.625,1.4)-.36*ringWave((b-53)*.625,1.337)+.517*ringWave((b-55)*.625,1.431);
    float drift=.061*sin(b*3.937)+.11*throb(b,{51,53,55},.771);
    auto a=T(0,3.626,0)*Ry(-.461);
    s.shadow(point(a),3.617);
    s.b.add(Roof(5.72,2.487,2.12,2,false,1.27).all(),T(5.571,3.174,-2.291));
    s.b.add(brackets(2),T(.719,2.691,-1.441)*S(.863));
    s.b.box(V(1.331,3.94,-1.319),V(4.177,.091,.071),timber);
    windBell(s,a,swing,drift,.111*sin(s.t*2.143),2,true,true);
    s.b.add(hall(1,4,true),T(-3,-4.714,-17.174)*S(1.337));
    s.b.add(pagoda(4,0),T(-24.13,-14.178,-19.31)*S(2.043));
    s.b.add(pagoda(7,0),T(23.19,-17,-25.4)*S(2.231));
    s.b.add(hall(1,0,true),T(-15.34,-18.731,-38.517)*S(2.31),1.18);
    for(int k:{-1,1}){
        Mat m=T(k*2.931,3.131,-2.541);
        lampion(s,m*S(.844),1,k==1?1:0,1.34,188+k);
        s.lamp(V(k*1.773,3.81,-.639),k==1?0x41d9fe:0xff6514,4.673,.431,9.81);
        s.lamp(V(.836*k,3.331,1.277),k==1?0xff7221:0x86e3ff,1.131,.171,3.47);
    }
    v3 eye=path({V(-1.381,2.714,.996),V(-.813,2.973,.956),V(-.041,3.163,1.317),V(.786,3.024,1.64),V(1.94,2.341,2.377)},v);
    v3 target=V(-.097+.391*v+.091*sin(v*PI),3.251-.273*v+.023*cosf(v*TAU),-.051);
    s.look(eye,target,65.81+13.41*pulse(u,.89,.151),-7.196*cosf(v*5.717),len(eye-V(0,3.351,0))-.107,.0226);
    s.near=.012;
    lanternRain(s,V(0,6.17,-11.3),V(41,24,11),293,.374,1.147,1.04);
    embers(s,V(.271,3.13,-.213),V(7,4.482,5),731,.0049,.961,1.761,166);
    auto bird=[&](float q){return V(-2.783+6.717*q,2.556+.117*sin(5*q)+.277*q,.71-.971*q);};
    float q=(u-.616)*2.316;
    if(q>-.14&&q<1.26)guide(s,bird,q,.387,32+s.local,-.51+.37*q,1.61,1.614);
    vibration(s,.917*throb(b,{51,53,55},.279));
    s.shutter=.412;
}
void courts(Show&s){
    float u=s.u,b=s.beat;float v=whip(u,.537);
    fengduAtmosphere(s,.872,1.039);
    s.water=false;
    auto bird=[](float q){
        float z=-29.81-309.17*q;
        float y=16.61f+218.736f*powf(max(0.f,q),1.69f)+4.77f*sinf(q*9.87)+9.31f*pulse(q,.534,.219);
        return V(-14.441*sin(q*TAU*1.47)+16.21*sin(q*4.814),y,z);
    };
    v3 eye=bird(v);
    v3 aim=mix(bird(v+.19f)+V(0,16.8-10.214*v,-8.41),V(0,282,-467),ss(v,.754,1)*.697);
    s.look(eye,aim,92-11.251*sin(PI*u)+4*pulse(u,.82,.132),11.831*sin(10.4*v+1.713)-5.71*cos(v*4.143));
    s.shadow(V(0,114,-246),285.114);
    s.w.custom[4]=Q(1.593,4.382,0,0);
    s.w.storm.x=.071*throb(b,{56,60,62,63},.419);
    s.w.wind.w=796;
    s.w.haze.w=.001641;
    s.w.fog.x=.00173;
    darkMoon(s,.142,.64,.16,1.2,.18);
    cloudsOverTown(s,2,1.132);
    float t=v+.0536f;
    guide(s,bird,t,2.419,s.local+35.74,-.653*cos(t*9.214),s.dur,2.34);
    lanternRain(s,V(0,126,-197),V(133,269,242),563,1.14,2.241,1.16);
    fallPaper(s,T(0,102,-221),V(92,219,241),1064,.714,1.411,.91,691,1.813,true);
    embers(s,V(0,114,-226),V(112,249,297),4321,.078,3.93,2.73,171);
    microSway(s,.748,1.131);
    s.shutter=.416;
}
void sequence(Show&s,int j){
    if(!j)metropolis(s);
    else if(j==1)eaves(s);
    else if(j<=4)crossing(s,j);
    else if(j==5)spans(s);
    else if(j==6)march(s);
    else if(j==7)chime(s);
    else courts(s);
}
}
}
