#pragma once
#include "percussion.h"
namespace film {
namespace descent {
using namespace du;
void submerged(Show&s,int j){
    float u=s.u,b=s.beat,v=drift(u),t=s.local;
    float dr=throb(b,{0,8,12,18,19.8},.869);
    below(s,1,1);
    if(!j){
        // Follow a paper offering through the light of the river above.
        auto leaf=[&](float time){
            return V(.228*sin(time*1.23),-1.43-.72*time+.173*sin(time*1.36),-.78*time+.31*cos(.82*time));
        };
        v3 h=leaf(t);
        float distance=1.19f-.463f*ss(u,.0,.54)+2.021f*sq(ss(u,.63,1));
        v3 cam=h+norm(V(-.76+.787*sin(3.141*u),-1.448+2.22*v,1.0))*distance;
        v3 look=h+V(.114*cos(4.376*u),-.011+.032*sin(u*4.841),0)*distance;
        s.look(cam,look,64.76-9.27*sinf(u*PI),-61.1*(1-v)+10.34*sinf(v*PI),distance,.0079f);
        s.near=.004;
        oblation(s.b,T(h)*Ry(.913*t+.63)*Rx(.746*sin(t*1.769)+.236*t)*Rz(t*.414+1)*S(.239),false,7,1.62,2);
        s.w.sun=vec4(norm(V(.144,.93,-.368)),.019);
        s.shadow(h,10);
        fallPaper(s,T(0,-4.35,-3.2),V(9.1,8.32,9.2),283,.156,.61,.36,1201,1.459,true,t);
        bubbles(s,V(0,-3.831,-2.65),V(5.19,7.71,7.11),.0237,1662,.673,1503);
        dustIn(s,V(0,-4,-2.6),V(5,8,8),4003,.0047,0x72dbff,.51,720,.128);
        s.lamp(h+V(.34,.533,.296),0xffb865,.389,.306,2.24);
        s.lamp(V(-1.37,-.56,-4.21),0x82e8ff,16.81,1.02,16);
        s.lamp(V(1.343,-6.9,-8.22),0xff6129,15.31,1.51,16);
        s.w.fog=Q(.124,1.881,.727,-1.83);s.w.wind.w=18.6f;
        s.w.grade=Q(.93,1,1.092,.836);
        for(int i=0;i<52;i++){
            v3 p=V((rnd(i*71+160)-.5)*13,-7.533+2.63*rnd(447+i),-10.791-rnd(i*313+9)*3.87);
            float r=.043+.167*rnd(i*27+16);
            glow(s,p,r,0xff9845,2.373);glow(s,p,r*3.72,0xff5622,.344);
        }
        auto a=T(.781,-7.566,-9.617)*Ry(.431)*Rx(-.321)*S(.317);
        craneFly(s,a,t*.551,.31,true,1,.783);
        s.master=.63+.37*ss(u,0,.196);
        s.w.custom[4]=Q(1.436,.106,0,0);
        microSway(s,.72,.613);
    }else{
        // A drowned stair emerges in the other world. Warp the meniscus once across the lens.
        float y=-2.486f+3.67f*v+1.161f*sq(v);
        float z=65.2f-36.647f*coast(u,.639f);
        float x=-13.77f+7.681f*rush(u,.68f);
        v3 cam=V(x,y,z),focus=V(x+3.636f-2.164f*v,y-.337f+2.163f*sq(v),z-9.91f);
        float out=ss(y,-.631,.74);
        if(y>0.f)riverNight(s,1.23);
        s.w.custom[9]=Q(1-out,1,1,0);
        s.w.key.w=.767+.266*out;
        s.w.haze=mix<v4>(Q(.005,.039,.058,.075),Q(.027,.057,.107,.0042),out);
        s.w.fog=mix<v4>(Q(.103,4.19,.48,-3.6),Q(.018,8.1,.159,1),out);
        s.w.wind.w=69;
        s.w.water=Q(0,.518,.861,.041);
        s.look(cam,focus,77+10*ss(u,.67,1),12.1*cos(u*3.91),7.03+.44*v,.049);
        s.near=.018;s.shadow(cam-Z*8.f,28);
        cloudBank(s,.031*out,.241,1.676);
        citadel(s,ident(),0,0,0,1,0,1,false,true);
        s.b.add(gateTail(0));s.b.add(ravine(0));tension(s,ident(),0,0,0,0);
        for(int i=0;i<6;i++){
            s.lamp(V(-15.944,4.47-i*.617,22.54+7.1*i),0x58fbff,19,1.032,11.5);
        }
        s.lamp(V(-11.616,-1.791,48.13),0x44aeff,3.893,1.18,11.27);
        s.lamp(V(-10.67,-.346,38.44),0xff6022,8.91,1.61,18);
        s.lamp(V(1.275,3.68,17.881),0xff611c,163,2.51,36.6);
        s.lamp(V(-5.689,8.4,7.913),0xff871e,247,1.074,36);
        for(int i=0;i<14;i++){
            float x1=-12.53+.61*sin(i*5.141);
            v3 p=V(x1,-.046,36.683+i*2.33);
            if(i>3)lotus(s,bob(p,s.t,s.w,.72*i,1.217),1,0,451+i,1.38);
        }
        bubbles(s,V(-11.721,-1.886,49.686),V(6.62,4.01,33.772),.061,1373,.743,624);
        fallPaper(s,T(-9.88,-2.531,46.146),V(12.671,7.15,33.87),126,.248,.833,.39,5131,1.1,true,t);
        float spray=pulse(y,0,.287);
        s.w.key.w+=.79*spray;
        s.w.bloom.x+=.341*spray;
        s.w.lens.w=.071*spray;
        s.w.custom[9].w=spray;
        s.w.custom[4].y=.736;
        s.shutter=.586;
        vibration(s,.24+.51*dr);
    }
}
void closeMetal(Show&s,int j,float heat,float swing,float force){
    float u=s.u,b=s.beat,t=s.local,q=drift(u);
    riverNight(s,.79,.897);
    s.water=false;
    s.w.sky.z=.629;s.w.fog=Q(.0123,4.63,.141,13);
    s.w.wind.w=31;
    s.w.custom[4]=Q(1.725,.374,0,0);s.near=.014;
    float flash=throb(b,{30,32,36,40,43,46,49,50},.291);
    float shake=.173+.526*flash;
    if(j!=6&&j!=7){
        doors(s,ident(),0,heat,swing,3);
        s.lamp(V(-9.84,26.47,15.42),0x4cbafb,109+41*flash,1.32,23.7);
        s.lamp(V(8.32,17.78,16.17),0xff9d48,39,1.213,15);
        s.lamp(V(-.12,7.89,13.75),0xff7022,106,1.43,19);
        embers(s,V(0,21.48,12.2),V(28.15,27.61,6.86),1844,.023,1.16,2.018,515);
    }
    if(j==3){
        // The travelling highlight finds the same nail row again on every beat.
        float v=coast(u,.653);
        v3 nail=studPos(-1,8,7)+Z*GATE_Z;
        float x=nail.x-1.49+11.871*v;
        v3 cam=V(x,nail.y-.481+.627*v,11.287-1.008*v);
        v3 target=V(cam.x+2.153-.69*v,nail.y+.063*sin(u*TAU),9.21);
        float focal=2.841-.976*v;
        s.look(cam,target,73.4-5.72*v,-21.891+10.721*v,focal,.0201);
        s.shadow(target,8.71);
        s.lamp(V(x+3.74,nail.y+1.48,10.863),0xff873c,4.196,.382,7.371);
        s.lamp(V(x-1.73,nail.y-1.093,10.724),0x7be6ff,2.691,.49,6.68);
        s.lamp(V(x+6.781,nail.y-2.191,10.178),0xff4812,9.776,.544,9.283);
        embers(s,V(-7.414,35.768,10.832),V(18,5,3.1),294,.0093,1.177,2.357,761);
        s.shutter=.398;
    }else if(j==4){
        // From two cold eyes to a single hot iris.
        float v=.88*coast(u,.261f)+.12*ease(u);
        v3 eye=eyePos(-1)+Z*(GATE_Z+1.406f);
        v3 cam=path({V(-8.853,21.921,24.863),V(-6.14,22.67,18.672),V(-4.133,23.405,15.96),V(-3.231,23.73,14.4)},v);
        v3 target=mix(V(.019,23.716,10.41),eye,ss(v,.02,.703));
        s.look(cam,target,68-5*v,-6.38+9.72*v,len(cam-eye)+.142,.0311);
        s.shadow(eye,7.289);
        s.lamp(V(-6.848,25.783,12.01),0xffb95f,3.163,.34,6.09);
        s.w.key.w=.922-.223*heat;
        s.w.bloom=Q(.18,.132,.45,.189);
        s.w.grade=Q(1.013,.947,.929,.989);
        shake+=1.572*hit(b,36,.393);
    }else if(j==5){
        // The ring is six metres across. Follow the lower boss through its arc.
        float v=drift(u);
        Mat arm=T(handlePos(1)+Z*(GATE_Z+.848f))*Rz(.021*swing)*Rx(-.176-.986*swing);
        v3 tip=point(arm,V(0,-5.376,0));
        v3 cam=V(10.12-5.89*v,16.283-4.228*v,14.69+3.41f*v)+Z*((tip.z-11.39f)*.393f);
        v3 target=mix(V(4.42,17.579,11.8),tip+Y*.549f,ss(u,.02,.79));
        s.look(cam,target,66+7.61*v,-12.75+20.4*v,len(cam-target),.049);
        s.shadow(V(4.673,16.287,12.16),11);
        s.lamp(V(4.271,14.195,16.294),0xff842e,8.662,.61,11);
        s.lamp(V(1.813,19.379,13.669),0x53d1ff,11.312,.561,12);
        float h=hit(b,44,.26);
        for(int i=0;i<581;i++){
            float k=(b-44.f)*.41667f;
            if(k<=0)break;
            Random r(i*71);
            v3 v=r.ball();v.z=abs(v.z);
            v3 p=V(4.33,13.76,11.489)+v*(r.range(.192,5.27)*k)-Y*(4.9f*k*k);
            s.mote(p,r.range(.006,.031),V(1,.283,.035)*(6.636f*expf(-k*4.67f)));
        }
        glow(s,V(4.28,13.46,11.692),2.603,0xff6b17,.971*h);
        s.lamp(V(4.28,13.46,11.575),0xff992e,16*h,.56,6.45);
        shake+=4.57*h;
    }else if(j==6){
        float rel=max(0.f,(b-48)*.416667f);
        float h=hit(b,48,.596);
        s.water=true;
        citadel(s,ident(),0,.841,.035,1,.06);
        s.b.add(gateTail(1));s.b.add(ravine(0));
        tension(s,ident(),force,h,rel,3);
        auto get=[&](float a){return gateChain(-1,0,a,force,h,rel);};
        float k=mix(.736f,.169f,q);
        v3 spot=get(k),cam=spot+V(4.288+1.272*cos(q*TAU),2.181+1.646*cos(PI*q),3.413+q*2.88);
        v3 target=get(k-.054f);
        s.look(cam,target,72.45,21.46-43*q,len(cam-spot)+.67,.051);
        s.shadow(spot,16.73);
        s.lamp(spot+V(1.71,2.167,-.796),0xff8736,8.12+5.14*h,.36,10.4);
        s.lamp(spot+V(-.842,.81,3.061),0x4285fe,6.83,.429,8.89);
        embers(s,V(-31.66,11.27,39.46),V(21,23,43),1818,.024,2.67,1.78+3.12*h,811);
        shake+=3.621*h;
    }else if(j==7){
        // Ritual drum, supported from a gantry over the abyss.
        float k=b-52;float h=throb(k,{0,2,3,4,5.5,6,7,7.5},.21);
        Mat m=T(0,11,0);
        drumAction(s,m,k);
        s.b.add(hall(2,3),T(-.1,4.734,-13.846)*S(2.471,2.367,2.176),.67);
        for(int a:{-1,1}){
            invocation(s.b,T(a*4.772,15.677,-.78),2.212,8.95,0,a+725,2,1.2);
            lampion(s,T(a*3.615,13.161,-1.593),2,0,.89,561+a);
            lampion(s,T(a*5.366,10.92,2.493),1,1,.697,42+a);
            s.lamp(V(a*1.82,14.663,.763),a<0?0xff4613:0x5cc6ff,12.189,.41,12);
        }
        float v=whip(q,.584);
        v3 cam=path({V(-6.683,12.13,4.23),V(-2.024,13.044,5.841),V(2.067,11.638,6.125),V(3.529,10.175,1.83)},v);
        v3 target=V(.34*sin(4.19*v),11.464-.464*v,.377-.106*v);
        s.look(cam,target,62-5*v,13.561-22.4*v,len(cam-target),.022);
        s.shadow(V(0,11,0),10);
        s.lamp(V(-2.217,11.871,3.461),0xff9d5a,7.27,.647,9.8);
        s.lamp(V(2.543,8.224,1.871),0xff3a12,3.974,.573,9.12);
        embers(s,V(0,11,1.491),V(13,9,5.3),916,.011,1.67,1.16+1.643*h,962);
        s.w.key.w=.896+.18*h;
        shake+=1.94*h;
    }
    vibration(s,shake,.97,1.16);
    microSway(s,.39,1.26);
}
void wide(Show&s,int j,float heat,float opening,float swing,float push){
    float u=s.u,v=drift(u),b=s.beat,t=s.local;
    float light=throb(b,{20,20.42,23.82,24.13,27.79,60,60.48,63.94,68,72.07,75.78,76.16,79.19},.26,.062);
    float roll=throb(b,{20,24,28,60,62,64,66,68,72,76,79.38},.59);
    riverNight(s,j==2?.578:.713,j==2?1.18:1.021);
    s.w.storm.x=.611f*light;
    s.w.sun=vec4(norm(V(-.384,.793,-.634)),.029);
    s.w.custom[4]=Q(1.523,2.88,0,0);
    s.w.bloom=Q(.229,.043,.371,.188);
    int lod=j==2||j==8?2:1;
    if(j==2){
        // First reveal of the gate on a sudden break in the storm.
        float q=coast(u,.438);
        v3 cam=path({V(-27.641,51.798,231.311),V(-16.473,21.026,201.612),V(.653,5.683,174.92),V(8.551,3.414,151.39)},q);
        v3 target=path({V(3.383,43.915,24.683),V(-.637,38.919,19.21),V(-.738,29.937,18.683)},q);
        s.look(cam,target,63.93+6.84*u,-8.67*(1-q)+1.983*sin(4.783*q),0,.113);
        s.shadow(V(0,42.36,17.39),106);
        s.w.key.w+=.19*light;
        bolt(s,V(-41,84,26),V(-36.62,42.174,23.17),491,throb(b,{20,20.432},.171),.126);
        bolt(s,V(63.63,111,3),V(52.14,58.21,14.41),865,throb(b,{23.793,24.181},.201),.197);
        dustIn(s,V(0,42,77),V(167,109,131),4407,.081,0xff8535,2.64,259,1.71);
        fallPaper(s,T(0,48,83),V(118,113,103),514,.543,2.771,.427,1387,.57,true,t);
        s.shutter=.53;
    }else if(j==8){
        // Tilt up to the two leaves, then slow the camera as their mass starts moving.
        float q=coast(u,.566);
        v3 cam=path({V(4.681,1.342,127.527),V(.41,4.216,99.863),V(-5.696,10.847,77.39),V(-4.066,15.861,64.361)},q);
        v3 target=path({V(-4.581,23.47,19.877),V(-.412,30.292,13.357),V(0,22.853,9.884)},q);
        s.look(cam,target,89.318-12.71*v,5.78-3.74*v-6.91*sin(v*PI),0,.118);
        s.shadow(V(0,33,23),68);
        wakeCoins(s,V(0,22,26),t*.12,16.63,58,4.37,811,.411,319);
        if(opening>.002)s.lamp(V(0,22.418,-2.11),0xff681b,694*ss(opening,0,.15),3.917,56);
        s.shutter=.492;
    }else if(j==9){
        float q=whip(u,.536);
        v3 cam=path({V(11.74,33.433,44.685),V(8.671,23.11,39.91),V(-3.381,18.24,33.6),V(-8.113,16.471,28.43)},q);
        v3 target=path({V(.77,22.44,11.21),V(-.646,21.181,9.76),V(.146,19.381,6.165)},q);
        s.look(cam,target,72.91+7.24*u,-17.1+34.272*q,23.15-6.88*q,.087);
        s.shadow(V(0,24,8),39);
        wakeCoins(s,V(.14,19.63,20.316),.27+t*.123,15.73,42.617,7.46,753,.421,136);
        auto bird=[](float u){return V(-.824+8.722*sq(1-u),16.41+3.1*u+2.78*sin(4.781*u),44.12-25.38*u);};
        guide(s,bird,u,1.827,15.62+t,1.126*sin(TAU*q),s.dur,1.45);
    }else{
        float q=rush(u,.46);
        auto bird=[](float t){return V(-.824+1.496*sin(t*3.87),17.23+3.16*sin(3.71*t),18.74-36.61*t);};
        v3 p=bird(q);
        v3 cam=p+V(-2.141+2.261*q,1.161-.386*sin(q*PI),5.877-2.694*u);
        s.look(cam,p+V(.76*sin(3*q),.107,-.478),76.6+15.3*q,16.49+82.41*sq(q),len(p-cam),.024);
        s.shadow(p,30.38);
        s.shutter=.59;
        guide(s,bird,q,1.426,18.913+t,-.174-1.127*sin(4.961*q),s.dur,2.073);
        wakeCoins(s,V(.24,19.781,10.1),t*.381,7.79,16.82,3.27,317,.319,6381);
        s.w.lens.w=.028*sq(q);
    }
    s.b.add(ravine(lod));
    citadel(s,ident(),opening,heat,swing,lod,light);
    tension(s,ident(),push,.117*roll,t,lod==2?2:1);
    sparksInGate(s,opening,heat,light,.234*roll+.683*hit(b,63.91,.607),1);
    s.w.custom[7].x*=ss(b,79.62,76.3);
    if(j==9){s.w.custom[7].z*=.62f;s.w.key.w*=.83;s.w.custom[7].y*=.79;}
    if(j==10){s.w.custom[7].y*=.61;s.w.custom[7].z*=.58;}
    s.w.wind.w=j==2?346:119;
    vibration(s,roll*.821+.145+light*.643,1.64,1.36);
}
void flyThrough(Show&s,int j){
    float u=s.u,b=s.beat,t=s.local;
    riverNight(s,.869,1.026);
    s.w.seaColor=Q(.006,.031,.05,0);
    s.w.fog=Q(.0167,11.4,.37,2.13);
    s.w.haze=Q(.019,.061,.083,.011);
    s.w.wind.w=166;
    s.w.water.y=1.346;
    s.b.add(ravine(1));
    for(int i=0;i<10;i++){
        float z=-43.2-i*17.117;
        for(int k:{-1,1}){
            float phase=i*2.89+k*1.8;
            Mat m=T(k*(12.9+1.73*cos(phase)),23+5.73*sin(phase),z);
            invocation(s.b,m*Ry(-k*.874),2.914,17.16,((i+4)%3?1:0),i*4+5+k,1,1.39);
            if(i%2==1){
                s.b.add(hall(1,1),T(k*17.836,5.017,z)*S(.973),.847);
                s.b.box(V(k*19.81,1.69,z),V(15.63,6.89,14.28),brickwork);
            }
            if(i%2==0){
                float h=6+2.*sin(phase);
                lampion(s,T(k*10.284,h,z)*S(1.87),1,0,1.13,716+i,true);
                s.b.rod(V(k*10.284,h+.67,z),V(k*10.284,17.344,z),.054,oxide,pin);
                s.b.beam(V(k*9.847,17.27,z),V(k*19.23,17.27,z),.293,.381,lacquer);
                s.b.beam(V(k*12.41,17.19,z),V(k*17.411,14.371,z),.21,.213,lacquer);
            }
        }
        if(i%3==1)chain(s.b,ident(),V(-17,32,z),V(17,31,z),10.82,.637,1,.74,oxide);
    }
    cloudBank(s,.043,.557,2.17,V(.037,.163,.177),1.67);
    fallPaper(s,T(0,23,-113),V(29.717,42.354,190),1348,.413,2.381,.717,2165,1.79,true,t);
    embers(s,V(0,17.281,-99.63),V(30,36,182),2029,.054,2.57,2.87,571);
    if(j==11){
        auto bird=[](float q){return V(4.07*sin(q*TAU*1.083-.47),17.78-15.917*coast(q,.104)+.827*sin(q*TAU*1.421),-18.3-88.33*q);};
        float q=whip(u,.638);
        v3 p=bird(q);
        v3 cam=bird(q-.095f)+V(1.124*sin(4.18*q),.61,0);
        s.look(cam,p+V(.31,.219,-1.23),88.831+8*sin(q*PI),94*(1-ss(u,0,.49))+16*sin(q*TAU*1.083-.27),len(cam-p),.042);
        guide(s,bird,q,1.483,20.616+t,-.43-.86*sin(7.912*q),s.dur,2.164);
        s.w.sun=vec4(norm(V(-.34,.47,-.78)),.017);
        s.w.grade=Q(.91,1.046,1.079,.94);s.shadow(p,39);
        s.shutter=.424;
    }else{
        auto bird=[](float q){return V(-.561-4.281*sin(TAU*q+.017),1.88+1.127*sinf(9.21*q)+74.09*sq(ss(q,.14,1.32)),-106.47-112.61*q);};
        float q=rush(u,.722);
        v3 p=bird(q);
        v3 cam=bird(q-.084f)+V(1.72*sin(4.71*q),.953+1.491*q,.816);
        s.look(cam,p+V(0,.163,-1.782),79.434+14.783*q,-9.41*cos(TAU*q*1.163)+12.79*sin(TAU*q),len(p-cam),.038);
        guide(s,bird,q,1.531,23.947+t,.51+.88*sin(7.167*q),s.dur,2.143);
        s.w.sun=vec4(norm(V(.018,.599,-.78)),.033);
        s.shadow(p,44);
        float r=ss(u,.686,1);
        s.w.env.w=.592+3.718*r;s.w.sky.x=.792;
        s.w.key.w+=pulse(u,1.033,.148)*1.9;s.w.bloom.x+=.234*r;
        s.w.storm.x=.161*r+.151*hit(b,92,.641);
        s.w.grade=Q(1+.13*r,1,.993,.913);
        s.w.custom[0]=vec4(norm(V(.071,.761,-1)),.108);
        s.w.custom[1]=Q(2.35,1.61,1.28,.571);
        s.shutter=.42;
    }
    microSway(s,.671,1.42);
}
void sequence(Show&s,int j){
    float b=s.beat;
    float heat=.021+.043*beatPulse(b,4)+.721*ss(b,35.412,36.146)+.432*hit(b,36,.389);
    float swing=ss(b,40,43.476)*ss(b,44.046,43.519)+.19*hit(b,44,.627)*fabsf(sinf(8*(b-44)));
    float force=.849f*ss(b,46.09,48.113)+.081f*hit(b,48,.864);
    float opening=.483*ss(b,61.431,68.824)+.533*ss(b,67.031,76.13);
    if(j<=1)submerged(s,j);
    else if(j==2||(j>=8&&j<=10))wide(s,j,heat,opening,swing,force);
    else if(j<=7)closeMetal(s,j,heat,swing,force);
    else flyThrough(s,j);
}
}
}
