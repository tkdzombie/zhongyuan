#pragma once
#include "firehair.h"
namespace longdeng {
inline const Batch& paw(int lod){
    return cached("longzhao"+str(lod),[&](Batch&b){
        // The palm faces down. Four knuckles and a recurved thumb make the
        // outline readable both from the side and underneath.
        auto orb=lod?ball:pearl;
        b.put(orb,T(0,.013,.127)*S(.209,.107,.233),warm);
        for(int j=0;j<5;j++){
            float q=j==4?-1.316:(j-1.5)*.513;
            float heading=j==4?-1.951:q*.93;
            auto m=T(.169*q,0,.193-.113*sq(q))*Ry(heading)*Rx(.117+.26*q*q)*S(1-.079*abs(q));
            b.put(orb,m*S(.09,.086,.147),redfoil);
            b.put(orb,m*T(0,.017,.137)*Rx(-.31)*S(.064,.079,.137),ormolu);
            b.put(orb,m*T(0,.036,.217)*S(.069,.077,.073),lemon);
            taper(b,m,"hook",{
                V(0,.036,.21),V(.011,.034,.256),V(.021,.013,.313),V(.031,-.066,.374),
                V(.043,-.173,.361),V(.046,-.217,.307)},
                {.047,.051,.041,.033,.017,.0001},ivory.emit(.761),lod,lod?29:11,7);
            if(lod){
                b.put(ringGeo(.157,24,6),m*T(0,.029,.249)*Rx(.5*PI)*S(.066),enamel);
                b.put(scute(1,1),m*T(0,.069,.076)*Ry(PI)*S(.137,.11,.203),pearlfoil);
            }
        }
        b.put(ringGeo(.147,27,7),T(0,.134,.141)*S(.135,.137,.116),lemon);
        b.put(orb,T(0,.121,.137)*S(.117,.057,.116),enamel);
        b.put(orb,T(0,.173,.137)*S(.049,.041,.047),lemon);
    });
}
inline const Batch& forearm(int lod){
    return cached("dragon arm"+str(lod),[&](Batch&b){
        auto main=tapered("tendon",{V(0,0,0),V(0,-.173,.037),V(-.021,-.261,.137),V(-.024,-.291,.347),V(0,-.36,.527)},
            {.103,.143,.121,.097,.111},lod);
        b.put(main,ident(),warm);
        for(int i=0;i<5;i++){
            float t=i*.23;
            auto m=T(0,-.179-.147*t,.019+.476*t)*Rx(-.51);
            for(int q=-1;q<=1;q++){
                auto tile=m*Rz(q*1.16)*T(0,.09,0)*Ry(PI)*S(.156,.146,.211);
                b.put(scute(1,lod),tile,i%3?redfoil:turquoise);
            }
        }
        du::setFret(b,T(.0,-.317,.47)*Rx(1.923),.117,.109,lod,enamel);
        for(int j=-1;j<2;j++){
            auto skirt=archedLeaf("cuff",{O,V(-.073,.061,-.183),V(.087,.09,-.41),V(.067,.181,-.79),V(.063,.219,-1.216)},
                {.011,.077,.109,.057,.0007},X,.374,.63,lod);
            b.put(skirt,T(.013,-.051,.013)*Rz(j*.67)*Rx(.19*j),animated(tear,.144,j*2.71+1.17));
        }
    });
}
inline const Batch& shoulder(int lod){
    return cached("dragon shoulder"+str(lod),[&](Batch&b){
        b.put(lod?ball:pearl,S(.219,.29,.247),crimson);
        taper(b,ident(),"bicep",{O,V(.141,-.129,-.126),V(.247,-.254,-.279),V(.273,-.367,-.447),V(.316,-.489,-.617)},
            {.211,.213,.171,.116,.119},crimson,lod);
        for(int i=0;i<5;i++){
            float t=i*.25;
            auto m=T(.149+.171*t,-.161-.316*t,-.094-.466*t)*Ry(-.213)*Rx(-.59);
            for(int j=0;j<4;j++){
                auto tile=m*Rz(-.71*j)*T(0,.164-.07*t,0)*S(.191,.173,.224);
                b.put(scute(1,lod),tile,i%3==1?redfoil:i%3==0?pearlfoil:turquoise);
            }
        }
        b.put(lod?ball:pearl,T(.316,-.489,-.617)*S(.147),crimson);
        auto end=T(.414,-.47,-.583)*Rz(-.5*PI);
        b.put(ringGeo(.147,27,7),end*S(.121),ormolu);
        b.put(ball,end*S(.111,.067,.116),enamel);
    });
}
inline void talons(Show&s,Mat m,int lod,float glow,float cycle,bool hind){
    for(int j:{-1,1}){
        float a=cycle+(j<0?PI:0);
        float r=.147+.357*sin(a),reach=hind?-.639:.31;
        auto joint=m*S(j,1,1)*T(.319,-.163,.127)*Ry(.147+.614*reach+.447*sin(a+.716))*Rz(r)*Rx(reach+.41*cos(a));
        auto fork=joint*T(.316,-.489,-.617)*Ry(.477+.317*cos(a))*Rx(.31-.541*sinf(a+.611)-.87*reach);
        auto hand=fork*T(0,-.36,.527)*Rx(.071+.39*sin(a+1.716))*Rz(-.59*r)*Ry(.29+.211*cos(a));
        s.b.add(shoulder(lod),joint,glow);
        s.b.add(forearm(lod),fork,glow);
        s.b.add(paw(lod),hand,glow);
    }
}
}
