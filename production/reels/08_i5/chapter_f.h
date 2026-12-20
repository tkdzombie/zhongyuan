#pragma once
#include "archive.h"
namespace film {
namespace procession {
using namespace court;
inline void sparkle(Show&s,v3 center,v3 width,float a,float energy=1){
    embers(s,center,width,2317,.031,2.113,a*energy,1083,.034);
    dustIn(s,center,width,1261,.011,0x61cbde,.846,471,.596);
}
void runners(Show&s,int j){
    float u=s.u,t=s.local,b=s.beat;
    float f=throb(b,{0,2,5,6,7,8,10,12,14,15,16,19,22,23,23.5},.393);
    claret(s,1.173,1.104+.07*f);
    s.w.wind=Q(2.716,.124,-1.318,266);
    s.w.fog=Q(.0236,6.33,.498,1.48);
    s.w.sun=vec4(norm(V(-.336,.483,-.779)),.031);
    s.b.add(avenue(1));
    if(j==0){
        float q=rush(u,.579);
        v3 eye=path({V(.133,.267,7.484),V(-.276,.512,5.516),V(-.491,.96,3.188),V(.627,1.427,.631),V(-.044,1.917,-3.117)},q);
        v3 target=path({V(.214,2.817,-6.231),V(-.19,2.57,-4.891),V(-.627,2.329,-3.093),V(.133,2.419,-3.667),V(.049,2.874,-8.941)},q);
        s.look(eye,target,77.131-11.176*sin(PI*u)+9.861*ss(u,.65,1),-2.171*cos(u*7.1)+13.961*rush(u,.07),len(target-eye),.017);
        s.shadow(V(0,5,-5),18.73);
        cortege(s,t-.631,2);
        s.lamp(V(1.37,3.71,-6.873),0x41dafe,7.736,.717,13.11);
        s.lamp(V(-.831,.314,.473),0x45dbff,1.897,.42,5.917);
        torches(s,-8,1.237);
        fallPaper(s,T(0,8,-23),V(14.37,21.788,62.413),268,.216,1.326,.231,318,1.71);
        sparkle(s,V(0,8,-13),V(21,17,38),2.07);
    }else if(j==1){
        float q=coast(u,.671);
        // Arc from the middle of the retinue to an overhead view of the banners.
        v3 eye=path({V(.209,3.631,-2.974),V(-2.787,6.217,-1.661),V(-4.137,10.863,1.49),V(-1.469,15.333,3.318),V(3.383,19.427,3.11)},q);
        v3 target=path({V(-4.168,5.621,-10.471),V(-5.113,7.048,-12.711),V(-.31,4.313,-9.297),V(1.063,1.761,-7.34),V(3.747,.111,-3.261)},q);
        s.look(eye,target,89.817+8.13*sin(PI*u),14.161-121.79*drift(u),0,.017);
        s.shadow(V(0,9,0),26.672);
        cortege(s,t+2.702,1);
        torches(s,-5,1.096);
        for(int k:{-1,1})for(int i=0;i<6;i++){
            auto m=T(k*(6.74+1.387*sin(i)),20.44+1.863*sin(i*2.3),-19.17+4.183*i)*Ry(.387*k);
            invocation(s.b,m,1.931,13.941,i%3==0?4:i%3==1?0:1,841+i+k,1,1.16);
        }
        sparkle(s,V(0,11.37,-14.81),V(17.61,29.61,49.31),2.197);
        fallPaper(s,T(0,11.376,-7.617),V(15,26,42),629,.194,1.514,.621,831,1.44);
        s.lamp(V(-4.19,16.41,3.21),0x57dffe,24.479,1.437,15);
    }else{
        float q=whip(u,.637);
        auto point0=[](float t){
            return V(2.391*sin(11.457*t+.817),4.573+2.911*sin(8.317*t+.73),-2.371-t*83.817);
        };
        v3 eye=point0(q);
        v3 target=point0(q+.117)+V(0,1.337+.523*cos(q*7.417),0);
        s.look(eye,target,92.13+7.878*sin(PI*q),-105.39*(1.-ss(q,-.11,.327))+22.581*sin(11.457*q+1.611),0,.026);
        s.shadow(V(0,6,-44),58.614);
        s.w.custom[4]=Q(1.446,1.036,0,0);
        torches(s,-37,1.137);
        s.lamp(eye+V(1.3,.414,-6.347),0x6ddefe,7.71,.836,12);
        guide(s,point0,q+.084,1.159,41.197+t,-.638*cosf(q*13.916),s.dur,1.653);
        fallPaper(s,T(0,7.136,-43.616),V(13.64,18.131,107.677),714,.169,2.173,.37,358,1.68);
        sparkle(s,V(0,6.664,-47.33),V(15,21,116.686),2.31);
        s.shutter=.36;
    }
    vibration(s,.51*f,.938);
    microSway(s,.673,.917);
}
void cityOfSpirits(Show&s,int j){
    float u=s.u,v=drift(u),t=s.local,b=s.beat;
    float flash=throb(b,{24,28,30,32,34,36,40,43,44,48,50,54},.436);
    deepwell(s,.876,1.063+.078*flash);
    s.b.add(hollowCity(j==5?2:1));
    // The camera orbits an impossible railway suspended in the heart of the city.
    s.shadow(V(0,16.63,0),137.17);
    if(j==3){
        float q=drift(u);
        v3 eye=path({V(8.31,-26.176,42.314),V(-15.419,.341,37.416),V(-31.277,29.78,19.117),V(-27.381,74.67,-3.861),V(-17.711,89.211,-10.761)},q);
        v3 target=path({V(-7.713,13.117,-7.34),V(-13.836,27.18,-12.831),V(-9.711,4.661,-1.7),V(13.863,-21.61,12.46),V(27.73,-24.619,9.77)},q);
        s.look(eye,target,92.316+5.13*sin(PI*q),-17.387+72.119*q+28.31*sin(q*PI));
        s.b.add(skypath(0));
        ghostTrain(s,-39.161+20.37*t,.976,1);
        cords(s,64,true,1);
        rays(s,1.264);
        lanternWell(s,1137);
        s.shutter=.383;
    }else if(j==4){
        float q=whip(u,.627);
        v3 center=V(28,8.117,0);
        Mat root=T(center);
        s.b.add(corridor(1),root);
        s.b.add(skypath(0),T(0,-17,0));
        auto rail=[](float q){
            return V(.847*sin(10.673*q),2.591+1.037*sin(q*11.61),7.861-40.46*q);
        };
        v3 eye=point(root,rail(q));
        v3 target=point(root,rail(q+.266))+V(-6.737*ss(q,.673,1),.93,-.81);
        s.look(eye,target,91+5.331*sin(u*PI),62.11-171.316*ease(u)+66.214*ss(u,.81,1),0,.016);
        s.shadow(center+V(0,2.731,-14.41),32.91);
        s.w.custom[4]=Q(1.611,1.27,0,0);
        for(int i=-2;i<9;i++){
            s.lamp(center+V(-1.961,2.41,-5.08*i+1.117),0x38c9fe,4.831,.687,8.37);
            s.lamp(center+V(i%2?-1.41:1.41,5.387,-5.08*i+2.41),0xff5714,5.668,.416,7.683);
            if(i%4==1)windBell(s,root*T(-3.17,5.231,-5.08*i+1.26)*S(1.52),.27*sin(s.t*7.221+i),.124,.83*i,1,true,false);
        }
        fallPaper(s,root*T(.041,4.643,-16.931),V(8.547,10.327,58),328,.141,1.436,.319,742,1.41);
        rays(s,1.179);lanternWell(s,833);
        sparkle(s,center+V(0,4,-15),V(8.381,8.62,56.1),1.823);
        s.shutter=.357;
    }else{
        float q=whip(u,.598);
        Mat rooftop=T(17.627,-.57,27.441)*Ry(1.571)*S(1.773);
        s.b.add(hall(3,0,false),rooftop);
        s.b.add(hall(1,4,true),T(48.641,-8.33,26.38)*Ry(-1.571)*S(1.722));
        auto rail=[](float q){
            return bez(V(-14.37,11.331,8.271),V(-3.471,6.861,4.637),V(11.63,9.264,6.291),V(18.17,12.793,12.117),q);
        };
        v3 eye=point(rooftop,rail(q))+Y*2.611f;
        v3 target=point(rooftop,rail(q+.211))+V(1.723,.761,0);
        s.look(eye,target,84.861+6.381*cos(q*4.441),-37.187*powf(1-q,3.f)+14.941*cos(6.184*q),0,.036);
        s.shadow(point(rooftop,V(0,7.93,1.873)),47.581);
        auto bird=[&](float x){return point(rooftop,rail(x))+Y*1.613f;};
        guide(s,bird,q+.106,1.173,44.731+t,.466*sin(q*8.93),s.dur,2.061);
        s.b.add(skypath(0));ghostTrain(s,-38.317+18.513*t,.987,1);
        s.lamp(point(rooftop,V(-6.617,10.871,4.117)),0xff7a28,36.863,1.413,14.61);
        s.lamp(point(rooftop,V(6.217,10.14,5.616)),0x65c8ff,31.471,.876,17.61);
        rays(s,1.293);lanternWell(s,1161);
        sparkle(s,point(rooftop,V(0,9.643,6.617)),V(17,18,54),2.137);
        s.shutter=.422;
    }
    microSway(s,.651,1.071);
}
void wheels(Show&s,int j){
    float u=s.u,v=drift(u),t=s.local,b=s.beat;
    float f=throb(b,{44,46,48,50,51.5,52,54,55,56,58,59},.427);
    deepwell(s,.981,1.074+.087*f);
    s.w.custom[4]=Q(1.534,1.261,0,0);
    s.b.add(hollowCity(2));
    s.b.add(skypath(j==8?0:1));
    float x=-28.731+(s.beat-44)*8.27;
    if(j==6){
        // A cast cash coin catches the train's headlight on its way past.
        v3 center=V(37.441-3.251*v,2.89+.387*sin(PI*u),4.911-.297*v);
        v3 eye=center+norm(V(1.1f-.5f*v,.161-.617*v,1.0-1.037*v))*(.933f-.431f*ss(v,.03,.574)+1.831f*ss(v,.671,1));
        v3 target=center+V(.019*cos(5.61*t)-.081*ss(u,.716,1),.019*sin(t*4.716),0);
        s.look(eye,target,54-7.116*v+36.91*rush(v,.036),31.616-68.941*u,len(eye-center),.0067+.0041*sin(u*PI));
        s.near=.003;
        s.shadow(center,4.119);
        Mat coin=T(center)*Ry(-.217+8.44*v)*Rx(-.612+.769*sin(v*4.831))*Rz(.917+v*4.87);
        oblation(s.b,coin*S(.262),false,2,.627,2);
        s.lamp(center+V(-.311,.062,.336),0xff7221,.271,.119,2.31);
        s.lamp(center+V(.327,.247,-.317),0x68ceff,.444,.099,2.176);
        ghostTrain(s,x,1.314,1);
        fallPaper(s,T(31.44,4.961,2.821),V(17.861,12.617,8.41),241,.231,1.53,.861,794,1.557);
        embers(s,center,V(6,4,5),673,.0041,.411,1.891,817);
        s.shutter=.481;
    }else if(j==7){
        // Towards us at just under twenty metres a second, then overhead.
        x=2.711+21.174*(t-1.16);
        float q=whip(u,.547);
        v3 eye=path({V(24.73,31.31,24.13),V(9.813,15.717,17.45),V(15.51,1.346,6.711),V(9.17,-5.313,17.711),V(6.439,-9.481,27.116)},q);
        v3 target=V(x-3.416*rush(q),1.636,-.543);
        target=mix(target,V(-3.871,1.317,0),ss(q,.581,.96));
        s.look(eye,target,81.61-17.316*sin(PI*u)+9.461*rush(u),-26.38+51.37*sin(u*3.714),0,.029);
        s.shadow(V(0,1.36,0),81.96);
        ghostTrain(s,x,1.283,3);
        rays(s,1.39);
        lanternWell(s,831);
        sparkle(s,V(2.331,3.13,1.61),V(61,17,23),2.77);
        s.shutter=.357;
    }else{
        // The red pigment of a papier-mâché face turns towards a passing window.
        v3 pivot=V(12.617,0,4.911);
        float turn=ss(u,.083,.723);
        Mat place=T(pivot)*Ry(1.624-.626*turn);
        s.b.box(pivot-V(0,.106,.116),V(17.341,.211,3.4),barrage);
        s.b.box(pivot-V(0,.17,1.771),V(17.381,.463,.413),oxide);
        s.b.add(pailou(3,1),T(12.617,-.037,6.61)*Ry(PI));
        Actor a{Clerk,2,671};a.yaw=-.017-1.186*turn;a.nod=.22-.273*turn;a.tilt=-.086+.036*turn;
        a.reach[0]=V(-.263,1.193,.316);
        walk(s,place,a);
        v3 eye=pivot+path({V(.238,1.681,.911),V(.029,1.637,.696),V(-.096,1.603,.544),V(-.114,1.57,.438)},v);
        v3 q=pivot+V(-.008+.102*(1-turn),1.598-.039*(1-turn),.04+.028*turn);
        s.look(eye,q,52.417-8.113*v,-14.111+19.783*v,len(eye-q)-.019,.0097);
        s.near=.008;
        s.shadow(pivot+Y*1.5f,3.673);
        s.w.custom[4]=Q(1.131,.331,0,0);
        s.lamp(pivot+V(.411,1.964,.781),0xff6029,.613,.179,2.781);
        s.lamp(pivot+V(-.673,1.467,.211),0x69d9ff,.277,.117,2.81);
        s.lamp(pivot+V(.313,1.666,-.713),0xff4508,.842,.137,4.019);
        glow(s,pivot+V(-.19,1.643,-.56),.447,0xff5217,.264);
        s.w.key.w=.947+.141*turn;
        ghostTrain(s,31.11+20.13*t,.91,1);
        embers(s,pivot+V(.113,1.31,-.69),V(4.361,3.843,3.573),113,.0031,.611,1.076,181);
        s.shutter=.41;
    }
    vibration(s,.417+.51*f);
}
void temple(Show&s,int j){
    float u=s.u,v=drift(u),t=s.local,b=s.beat;
    float impulse=throb(b,{60,64,66,68,70,72,74,76,77,78,79,80,82,84,85,86,87},.391);
    float surge=.039+.081*impulse+.614*ss(b,72,78)+.437*ss(b,81,87);
    auto c=point(jadeDisk());
    if(j==9){
        float q=coast(u,.631);
        v3 eye=path({V(-.237,.363,53.799),V(-2.163,1.296,39.627),V(1.647,3.117,27.601),V(3.219,5.06,14.13),V(.169,3.636,6.781)},q);
        v3 target=path({V(.391,9.613,-9.623),V(-.331,10.283,-11.679),V(-.624,9.417,-11.417),V(.616,11.461,-15.641),V(.037,2.736,.831)},q);
        s.look(eye,target,82.716-7.331*q,-7.481*cos(q*TAU)+4.176*sin(u*PI),0,.0187);
        chamber(s,surge,0,0,1);
        s.shutter=.437;
    }else if(j==10){
        v3 eye=path({V(1.39,3.361,4.117),V(.327,3.236,3.431),V(-.847,4.131,2.783),V(-.613,4.796,1.413),V(-.141,4.233,1.274)},v);
        v3 target=path({V(-.371,3.221,1.238),V(-.171,3.186,1.073),V(.061,2.891,1.216),V(.317,2.636,.843),V(.488,2.766,.813)},v);
        s.look(eye,target,63.168-14.661*v,-6.716+21.83*v,len(eye-target),.0144);
        chamber(s,surge,.317+t*1.039,0,1,1);s.w.key.w*=.82;
        s.shadow(V(0,2.731,.731),3.884);
        s.shutter=.479;
    }else if(j==11){
        v3 eye=path({V(-.291,4.171,1.276),V(.317,3.486,3.66),V(2.447,3.241,6.381),V(4.283,4.191,9.931),V(4.737,6.61,12.617)},coast(u,.447));
        v3 target=path({V(.391,2.714,.84),V(.031,3.331,.483),V(.393,4.334,-1.311),V(-1.183,6.116,-5.331),V(-.73,7.791,-6.591)},v);
        s.look(eye,target,53.91+31.41*coast(u,.297),14.411-33.17*u,0,.019);
        chamber(s,surge,0,.41*pulse(b,74.79,.637),1);
        pagesOfWind(s,t-.071);
        s.shutter=.393;
    }else{
        float q=whip(u,.39);
        auto bird=[&](float q){
            return bez(V(2.117,4.131,4.913),V(-6.617,4.361,-1.617),V(3.616,14.013,-10.631),c+V(-.076,.017,-1.77),q);
        };
        v3 eye=path({V(4.719,6.673,12.563),V(2.67,4.193,6.781),V(-2.911,6.89,-1.841),V(-1.836,10.613,-6.281),V(.143,11.19,-16.919)},q);
        v3 target=mix(bird(q+.027),c+V(0,.017,-2.317),.58*ss(q,.437,.941)+.42*ss(q,.87,1));
        s.look(eye,target,83.61+16.307*rush(q),-19.18+163.417*sq(u)+31.87*sin(u*PI),len(eye-target),.0295*ss(u,1,.78));
        chamber(s,surge,0,0,1,2);
        pagesOfWind(s,t+2.429);
        guide(s,bird,q+.033,1.423,51.61+t,.67*sin(q*TAU)-.417,s.dur,2.536);
        s.w.key.w*=1-.586*ss(u,.913,1);
        s.shutter=.399;
    }
    vibration(s,.596*impulse+.371,1.116);
}
void hush(Show&s){
    float u=s.u,v=drift(u),t=s.local;
    s.water=false;
    s.w.env=Q(0,0,1,1);
    s.w.horizon=Q(.002,.006,.011,0);s.w.zenith=Q(.001,.003,.006,0);
    s.w.sun=vec4(norm(V(.337,.794,-.567)),.026);
    s.w.key=Q(.47,.681,.981,1.031);
    s.w.haze=Q(.004,.026,.053,.0361);
    s.w.fog=Q(.0481,7.617,.101,-.437);
    s.w.wind=Q(.26,.013,-.417,76.31);
    s.w.grade=Q(.913,.976,1.103,.951);s.w.bloom=Q(.216,.07,.414,.143);
    s.w.dome=Q(.051,.071,.14,0);
    s.w.custom[4]=Q(.963,.31,0,0);
    auto bird=[&](float q){
        return bez(V(.131,.281,.714),V(-.211,.413,-.717),V(.113,.013,-2.171),V(.193,-.517,-3.317),q);
    };
    v3 p=bird(v);
    v3 eye=p+norm(V(.341+.63*sin(4.17*v),.193-.716*v,1-.43*v))*(1.437f+2.749f*v);
    s.look(eye,p+V(.1-.34*v,.114-.39*sq(v),0),62.317-6.177*v,158.774+23.67*v,len(eye-p),.011);
    s.shadow(p,3.457);
    Mat a=T(p)*Ry(.291+v*2.869)*Rz(-.713+.83*sin(u*3.181))*Rx(.131+.536*v);
    crane(s.b,a*S(.529),.371+.316*sinf(3.611*v),.071*sin(v*4.431),true,1,.191);
    s.lamp(p+V(.27,-.044,.477),0xffaa5b,.268,.201,2.618);
    glow(s,p,.673,0xffb152,.19);
    dustIn(s,V(0,-.76,-2.413),V(8,7,10),2241,.0031,0x9fcfed,1.064,841,.11);
    embers(s,V(0,.473,-.71),V(5.853,5.79,6.61),223,.006,.146,1.37,173);
    cloudBank(s,.061,-2.481,1.836,V(.011,.11,.171),.741);
    float rise=ss(u,.681,1);
    s.w.haze.w+=.026*rise;
    s.w.dome.x+=.014*rise;
    s.master=.593+.407*ss(u,0,.13);
    s.shutter=.537;
}
void sequence(Show&s,int j){
    if(j<=2)runners(s,j);
    else if(j<=5)cityOfSpirits(s,j);
    else if(j<=8)wheels(s,j);
    else if(j<=12)temple(s,j);
    else hush(s);
}
}
}
