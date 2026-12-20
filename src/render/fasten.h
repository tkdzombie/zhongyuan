#pragma once
#include "taken.h"
namespace crossing {
inline const Batch& lintel(){
    using namespace du;
    return cached("heirloom",[](Batch&b){
        // The case, shoulder hooks, thumb wheels and bent bail are separate castings.
        auto stone=Surface(0x646661,.227,.838,.041).map(BronzeOx,.74,1.3);
        b.put(bevelBox(.116,8),S(6.181,2.651,1.447),stone);
        b.put(bevelBox(.197,8),T(0,.027,.369)*S(6.63,2.17,.93),patina);
        b.put(bevelBox(.091,6),T(0,0,.534)*S(5.831,2.173,.846),scroll(2,.77,.171));
        for(int k:{-1,1}){
            Mat m=S(k,1,1);
            b.put(bevelBox(.121,6),m*T(2.431,-.026,.0)*S(.51,3.13,1.967),scaleIron);
            for(int j:{-1,1}){
                b.put(bevelBox(.111,4),m*T(2.431+j*.211,-.036,.047)*S(.147,3.11,1.936),smokeGold);
                b.box(m,V(1.11,j*1.161,.694),V(2.236,.191,.311),trim(2,.17,.117));
                b.put(bevelBox(.084,6),m*T(1.391,j*1.337,0)*S(2.883,.18,1.19),lead);
                b.put(sph,m*T(2.43,j*1.14,1.071)*S(.121,.121,.087),gilt);
            }
            auto stud=m*T(2.43,.017,1.061)*Rx(PI*.5);
            setFret(b,stud,.316,.26,2);
            b.put(roundPost,stud*T(0,.174,0)*S(.216,.146,.216),sunGold);
            b.put(sph,stud*T(0,.19,.0)*S(.17,.134,.17),jade);
            for(int j=0;j<14;j++){
                b.put(ball,m*T(1.27+.061*j,.951,.917)*S(.024),sunGold);
                b.put(ball,m*T(1.27+.061*j,-.951,.916)*S(.024),sunGold);
            }
            setFret(b,m*T(3.131,0,0)*Rz(PI/2),.789,.916,2);
            b.put(roundPost,m*T(3.68,0,0)*Rz(1.571)*S(.717,.243,.717),stone);
            b.put(ringGeo(.163,63,12),m*T(3.66,-.64,.04)*Rx(1.571)*S(.41),brass);
            b.put(roundPost,T(2.011*k,1.216,0)*S(.416,.374,.416),brass);
        }
        for(int i=0;i<5;i++){
            float r=1.361-i*.095;
            float z=1.037+.046*i;
            b.put(roundPost,T(0,0,z)*Rx(PI*.5)*S(r,.223,r),i%2?stone:oxide);
            b.put(ringGeo(.0231,99,9),T(0,0,z+.093)*Rx(PI*.5)*S(r),smokeGold);
        }
        for(int i=0;i<48;i++){
            auto a=Rz(TAU*i/48)*T(0,1.227,1.19);
            b.put(pearl,a*S(.026),gilt);
            b.box(a*Rz(.791),V(0,0,-.024),V(.086,.086,.061),brass);
        }
        b.put(roundPost,T(0,0,1.369)*Rx(PI*.5)*S(.991,.113,.991),stone);
        b.put(ringGeo(.081,72,14),T(0,0,1.42)*Rx(PI*.5)*S(.923),sunGold);
        b.put(ringGeo(.091,68,8),T(0,0,1.41)*Rx(PI*.5)*S(.812),cutgold);
        for(int i=0;i<7;i++){
            auto m=Rz(i*TAU/7)*T(0,.657,1.411)*Rz(.786);
            b.box(m,O,V(.113,.113,.093),oxide);
            b.put(pearl,m*T(0,0,.047)*S(.026),redglow);
        }
        b.put(cylinder,T(0,0,1.471)*Rx(PI*.5)*S(.671,.111,.671),stone);
    });
}
inline Mat talisman(float b){
    float fall=ss(b,55.37,57.61);
    float k=max(0.f,b-57.61f);
    float h=14.61f*(1.f-fall*fall)+.169f*abs(sinf(9.3*k))*expf(-1.73*k);
    return T(0,17.37+h,13.617)*Rx(-.034-.097*(1-fall)+.091*expf(-1.17*k)*sinf(9.3*k))*Rz(.271*sq(1-fall));
}
inline void seal(Show&s,Mat crest,float gain,float beat){
    using namespace du;
    s.b.add(lintel(),crest,1.07);
    auto shank=assets.make("lock bail",[](Mesh&m){
        vector<v3> a={V(-2.011,.913,0),V(-2.011,2.42,0),V(-2.011,3.111,0),V(-1.831,3.379,0),V(-1.49,3.461,0),V(.21,3.461,0),V(1.57,3.461,0),V(1.87,3.379,0),V(2.011,3.1,0),V(2.011,2.427,0),V(2.011,1.117,0)};
        tube(m,121,21,[&](float u){return spline(a,u);},.219);
    });
    s.b.put(shank,crest*T(0,.913*(1-ss(beat,57.71,58.51)),0),graymetal);
    auto label=Surface(0xffc961,.227,.781,1.037+gain*1.917).map(BronzeOx,.171,.337);
    s.b.put(roundPost,crest*T(0,0,1.529)*Rx(PI*.5)*S(.712,.023,.712),patina);
    s.b.put(ringGeo(.031f,96,9),crest*T(0,0,1.539)*Rx(PI*.5)*S(.657),sunGold);
    s.b.put(sculpt("homing"),crest*T(0,.061,1.537)*S(.871,.871,1.41),label);
    float tension=ss(beat,55.74,57.63);
    float t=max(0.f,beat-57.63f);
    for(int k:{-1,1}){
        float mag=3.717*(1-tension)+.447+.361*expf(-1.77*t)*sinf(t*8.53);
        du::chain(s.b,crest,V(k*3.77,-.274,.037),V(k*24,7.171,-.1),mag,.763,2,.19+.347*gain,du::lead);
        du::chain(s.b,crest,V(k*3.77,-.717,-.34),V(k*44,-1.814,-3.716),mag*1.31,.861,2,.09,du::oxide);
        if(t>0){
            Random r(329+k);
            for(int i=0;i<571;i++){
                auto v=r.ball()*V(7.717,4.617,3.731)+V(k*1.41,3.331,1.73);
                auto p=point(crest,V(k*2.47,1.37,.43)+v*t-Y*(3.17*sq(t)));
                float power=fade(t,0,.087,.719,2.13);
                s.mote(p,r.range(.017,.037),lin(i%2?0xff9317:0xffce41)*(2.61f*power),.77,3,v*.019);
            }
        }
    }
    auto p=point(crest,Z*1.674f);
    glow(s,p,3.17,0xff820c,.76*gain);
}
}
namespace film {
namespace confluence {
inline void fallingBolt(Show&s){
    float b=s.beat,q=drift(s.u);
    float release=1-ss(b,53.7,56.17);
    float jolt=throb(b,{56.17,57.61,58.51,59.47},.216,.076);
    auto root=doorway()*T(0,6.31+1.174*q,0);
    auto crest=root*talisman(b);
    auto focus=point(crest,Z*1.53f);
    auto cam=point(root,path({V(-23.71,16.47,43.71),V(-14.37,19.631,36.11),V(-8.137,21.37,29.61),V(-4.711,21.73,23.73),V(-1.43,18.871,21.14),V(.61,17.316,19.137),V(.029,17.234,17.916)},q));
    auto target=mix(point(root,V(.174,22.437,11)),focus,ss(q,.361,.714));
    s.look(cam,target,79+7.17*sin(PI*q)-27.31*ss(q,.593,1),21.7-29.317*q+6*ss(q,.67,1),len(cam-target),.036);
    lighting(s,.46*jolt,.677,false);
    s.w.fog=Q(.00531,17,.361,41);
    s.w.custom[4].y=2.11-1.93*q;
    s.w.sun=vec4(norm(V(-.841,.346,-.437)),.041);
    s.w.key=Q(.717,1.137,1.97,.94);
    s.w.bloom=Q(.281,.076,.36,.127);
    s.shadow(target,111-91*q,131);
    for(int k:{-1,1}){
        s.lamp(point(root,V(k*4.91,18.716,17.3)),k>0?0xff5721:0x7cdbff,9.37+71*jolt,1.73,43);
        s.lamp(point(root,V(k*9.3,27.11,14.317)),k<0?0xff8216:0x57dbff,117+61*jolt,2.37,63);
    }
    float pulse=throb(b,{57.61,58.51},.419,.091)+1.93*ss(b,59.17,60.13);
    s.lamp(focus+V(-3.91,2.43,1.71),0xff9d33,1.61+7.1*pulse,.761,9.73);
    seal(s,crest,pulse,b);
    harbour(s,root,.941f*release,1.137-ss(q,.36,.641)+jolt,.447*hit(b,56.17,.74),2,jolt);
    s.b.add(city::cityBanks(0));
    s.b.add(city::crossing(0));
    du::embers(s,point(root,V(0,19.17,16.73)),V(73,47,27),1471,.047,6.61,1.43,263,.619);
    if(q>.84)glow(s,focus,.761,0xff7a16,.537*ss(q,.84,1));
    vibration(s,.119+1.76*jolt,1.214);
    s.shutter=.411;
}
}
}
