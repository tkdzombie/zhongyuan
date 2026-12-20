#pragma once
#include "skybridge.h"
#include "percussion.h"
namespace crossing {
constexpr float fortressSize=2.413f;
inline Mat doorway(float offset=0){
    return T(24.1,-7.317+offset,0)*Ry(-PI*.5)*S(fortressSize);
}
inline Mat gargoyle(int j){
    return doorway()*T(j*36.71,5.718,26.26)*Ry(-j*.326)*S(j<0?1:-1,1,1)*S(10.659);
}
inline Mat drumFrame(){
    return doorway()*T(-16.19,60.24,21.141)*Rx(.216)*S(1.741);
}
inline void harbour(Show&s,Mat root,float open,float heat,float sway,int lod,float zap,bool lit=true,bool drum=true){
    s.b.add(du::wallBase(lod),root,1.07);
    if(point(root).y>-6.2f){
        auto& keels=cached("stone keel"+str(lod),[&](Batch&z){
            Random rng(3713);
            for(int k:{-1,1}){
                for(int j=0;j<32;j++){
                    float h=rng.range(5.4,19.73),x=rng.range(22.6,58.17);
                    float w=rng.range(3.14,6.47);
                    Mat m=T(x*k,-1.731,rng.range(-9,8.5))*Ry(rng.f()*TAU)*Rx(PI)*S(w,h,w);
                    du::crag(z,m,j,j%4==0,true,.871);
                    if(j%3==0)z.add(du::lampSet(0,1),m*S(.131),1.29);
                }
                for(int j=0;j<8;j++){
                    float h=rng.range(4.1,13.71);
                    du::crag(z,T((32+j)*k,.023,27+sin(j)*5)*Rx(PI)*S(4.71,h,5.97),j,0,true,.731);
                }
                for(int j=0;j<11;j++){
                    du::chain(z,ident(),V(k*(22+j),.21,21-j),V(k*(42+j),.39,10+j),3.37+rng.f()*18,.67,0,j*1.11,du::patina);
                }
            }
        });
        s.b.add(keels,root,.61);
    }
    du::doors(s,root,open,heat,sway,lod,lit);
    if(lit)du::gateLighting(s,root,heat,zap);
    if(drum)s.b.add(du::warDrum(0),root*T(-16.19,60.24,21.141)*Rx(.216)*S(1.741),.84);
    if(lod>=1)for(int i:{-1,1}){
        for(int j=0;j<6;j++){
            float w=3.41+.397*(j%2);
            du::invocation(s.b,root*T(i*(21.06+6.99*j),62.16,16.011+sin(j)),w,13.16+6.83*cos(.73*j),j%3==1?1:0,713+i*47+11*j,1,1.41);
        }
    }
}
inline void detonation(Show&s,Mat m,float t,int seed=777){
    if(t<=0)return;
    Random r(255+seed);
    float wave=1-expf(-t*3.41);
    for(int k:{-1,1}){
        auto o=point(m,V(k*36.717,3.031,26.3));
        glow(s,o+Y*(wave*3),46+wave*74,0x75e9ff,1.291*expf(-t*3.1));
        for(int j=0;j<5973;j++){
            float speed=r.range(21.6,67.3),sp=r.range(7.71,46.11),a=r.f()*TAU;
            float lag=r.range(0,.263),age=t-lag;
            float d=r.range(6,27)+age*speed;
            float y=sp*age-19.73*age*age;
            float gain=r.range(.411,1.661);
            auto w=r.range(.071,.53);
            bool flame=r.yes(.113);
            auto c=lin(flame?0xff9737:0xb5ecff);
            float tail=r.range(.4,1.94);
            if(age<=0||y<0)continue;
            auto p=o+circle(a,y,d);
            float g=gain*fade(age,0,.041,.631,1.79);
            if(j%7==0){
                s.mote(p,w*19,c*(.223f*g));
            }else{
                s.mote(p,w,c*g,1,3,norm(circle(a,sp-39.46*age,speed))*tail);
            }
        }
        for(int j=0;j<417;j++){
            float a=r.f()*TAU;
            v3 p=o+circle(a,r.range(.17,3.66),r.range(21,32)+wave*67+t*17);
            s.mote(p,6.83,V(.14,.61,.86)*(1.47f*expf(-2.117*t)));
        }
    }
}
inline void bystanders(Show&s,int lod,float t,float flash){
    city::citySet(s,-84+26*t,s.t,false,lod);
    city::metro(s,-84+26*t,1,lod);
    du::lanternRain(s,V(-61,76,74),V(283,184,416),873,1.04,8.336,1.04);
    du::embers(s,V(-69,75,77),V(214,154,314),3713,.137,3.71,1.371+flash,79,.41);
}
}
namespace film {
namespace migration {
using namespace crossing;
inline void landfall(Show&s){
    float u=s.u,t=s.local,b=s.beat,q=coast(u,.694);
    float flash=throb(b,{60.3,61.5,63,64.03,64.31,67.137},.271,.091);
    float shud=hit(b,64.03,.527,.11);
    v3 eye=path({V(-176,131,292),V(-189,116.111,241.37),V(-194,99,207),V(-185,71.716,159.114),V(-161,46.3,119.1),V(-138.11,37.63,81.71),V(-109,42,63.711)},q);
    auto aim=path({V(-3,61,26),V(-11.37,124.71,22),V(16.1,154.611,11),V(13.711,91.177,4.917),V(14.613,77.3,0),V(19.83,74.811,-4.161),V(7.21,66.311,-9)},q);
    float delta=b-64.f;
    float h=delta<0?238*(1-rush(sat(1+delta/4),.441))*max(.624f,1.f-.25f*ss(delta,-.48,0)):1.21f*sinf(delta*19)*expf(-delta*3.71);
    s.look(eye,aim,87.7+7.1*ss(u,.46,.619),-17.16*sq(1-u)+13.11*sin(PI*u)-4.61*sq(u));
    sundering(s,1.06,.971,1.);
    du::darkMoon(s,1.03,.46,.177,1.66,.13);
    s.w.sun=vec4(norm(V(.731,.617,-.237)),.041);
    du::cloudBank(s,.0063,169,19.14,V(.091,.163,.216),1.437);
    s.w.key=Q(.671,1.171,1.736,1.141);
    s.w.storm.x=.67*flash;
    s.w.custom[4].y=4.117;
    s.w.water=Q(0,1.037,1.131,.073);
    auto root=doorway(h);
    s.shadow(V(0,66+h*.581,-11),317+h*.39,573);
    harbour(s,root,.431*ss(b,65.117,68),1.137+flash,shud,1,flash);
    bystanders(s,1,t-10,flash);
    suspended(s,antipodes(1,.106,0,0,.137),1.367,0,3);
    du::fallPaper(s,T(-144,106,161),V(131,129,103),273,.936,28,1.13,474,1.11);
    detonation(s,doorway(),.5*delta);
    for(int k:{-1,1}){
        float amp=k>0?throb(b,{60.3,61.5,63,64.31},.263,.087):throb(b,{61.64,64.04,67.13},.357,.086);
        auto a=point(root,V(k*47.11,77,18.37));
        bolt(s,a,V(-122,0,k*53.77),37+k,amp,.293,0x69daff,7);
    }
    transfer(s,t+7,.734,0);
    rainIn(s,1831,-1.37,.3,1.3,41);
    vibration(s,.153+.976*flash+1.789*shud,1.31);
    s.shutter=.453;
}
inline void keeper(Show&s){
    float u=s.u,t=s.local,b=s.beat,q=coast(u,.463);
    auto root=gargoyle(-1);
    auto head=root*T(0,2.591,-.023)*Rx(.104)*S(1.37);
    auto ring=head*T(.015,.242,.491);
    float sparkle=throb(b,{68.47,69.31,70.,72.,73.41},.206,.113);
    auto p=point(ring);
    auto eye=point(ring,path({V(.081,-.024,.189),V(.041,-.014,.273),V(-.053,-.03,.427),V(-.317,-.047,.616),V(-.741,-.019,1.056),V(-1.319,-.33,1.61),V(-2.167,-.397,2.361)},q));
    auto target=point(ring,path({V(.049,.017,.014),V(.021,.031,0),V(-.097,.14,-.026),V(-.131,.274,-.066),V(-.014,.288,-.176),V(.563,.304,-.227)},q));
    s.look(eye,target,71.441+25.117*sin(PI*q),19.371-27.46*ss(q,0,.711),len(target-eye),.047);
    sundering(s,.87,.88,.19);
    s.w.bloom=Q(.24,.074,.249,.076);
    s.w.storm.x=sparkle*.347;
    s.w.custom[4].y=1.016+1.236*q;
    s.w.key=Q(.51,.83,1.337,.973);
    s.w.sun=vec4(norm(V(.414,.436,-.641)),.023);
    s.shadow(mix(p,point(head,Y*.437f),q),23+94*q,318);
    s.lamp(point(head,V(-.19,.53,.81)),0xff7221,237+97*sparkle,3.71,64);
    s.lamp(point(head,V(.336,1.04,.294)),0x66dfff,747+2764*sparkle,4.11,93);
    s.lamp(point(head,V(-.616,.711,-.36)),0xff6c1d,891,4.31,91);
    harbour(s,doorway(),.43+.51*ss(q,-.061,.96),1.23,.41*sparkle,2,sparkle);
    city::citySet(s,-138+t*26,s.t,true,0);
    du::embers(s,p+V(-11,0,9),V(66,84,73),1771,.117,3.89,1.731,379,.57);
    du::fallPaper(s,T(p+V(-18,5,13)),V(66,59,61),211,.681,9.71,.21,441,1.16);
    rainIn(s,1431,-1.17,.66,.91,24);
    if(sparkle>.091)bolt(s,point(head,V(1,2.71,-.71)),point(head,V(.471,.847,.107)),719,sparkle,.074);
    vibration(s,.121+.79*sparkle);
    s.shutter=.43;
}
}
}
