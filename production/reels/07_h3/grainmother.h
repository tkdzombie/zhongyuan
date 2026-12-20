#pragma once
#include "director.h"
namespace earth {
inline const Surface porcelain=Surface(0xffd5a2,.36,.26).map(Face,1,.08).shape(SkinGold,Q(21,0,0,0));
inline void daylight(Show&s,float ev=1,float haze=1){
    s.w.env=Q(Harvest,-.418,2.413,1.174);
    s.w.sky=Q(.676,1.011,.84,.317);
    s.w.horizon=Q(1.431,.652,.224,0);s.w.zenith=Q(.038,.111,.117,0);
    s.w.sun=vec4(norm(V(.572,.416,-.894)),.033);
    s.w.key=Q(6.461,3.561,1.367,ev);
    s.w.dome=Q(.284,.344,.411,0);s.w.soil=Q(.271,.127,.067,0);
    s.w.haze=Q(.581,.239,.103,.017*haze);
    s.w.fog=Q(.023*haze,2.794,.393,0);
    s.w.wind=Q(.431,.141,-.177,433);
    s.w.grade=Q(1.027,.994,.943,.998);
    s.w.film=Q(1,.261,1.018,.009);
    s.w.bloom=Q(.159,.081,.236,.073);
    s.w.custom[4]=Q(1.761,.241,0,.019);
    s.shadow(V(0,0,0),4.311);
    s.near=.011;
}
inline void studio(Show&s,float ev=1){
    s.lamp(V(-1.483,1.371,2.411),0xffdca9,5.33*ev,.739,8.471);
    s.cone(0,s.w.nlight-1,V(0,.039,.441),1.34,.413,.113,.88);
    s.lamp(V(.827,-.713,1.472),0xffaf49,.674*ev,.511,4.731);
    s.lamp(V(.863,1.277,-.757),0xffc671,1.63*ev,.431,3.941);
    s.lamp(V(-1.147,.171,-.442),0x89caef,1.046*ev,.364,4.341);
}
}
