#pragma once
#include "furnish.h"
namespace home {
void inside(Show&s,float light=0,float ev=1,float lamp=1){
    s.water=false;
    s.w.sun=vec4(norm(mix(V(.418,.447,-.917),V(.661,.331,-.789),light)),.027);
    s.w.key=vec4(mix(V(.23,.536,.813),V(2.683,1.419,.663),light),ev);
    s.w.dome=vec4(mix(V(.053,.067,.112),V(.141,.171,.249),light),0);
    s.w.soil=vec4(mix(V(.037,.027,.021),V(.121,.089,.062),light),0);
    s.w.env=light>.81?Q(CityNight,.21,2.4,.61):Q(CityNight,-.23,2.41,.46);
    s.w.sky=Q(.733,.786,.93-.619*light,4.313-3.141*light);
    s.w.horizon=vec4(mix(V(.121,.271,.371),V(.85,.631,.456),light),0);
    s.w.zenith=vec4(mix(V(.011,.021,.073),V(.166,.327,.43),light),0);
    s.w.haze=vec4(mix(V(.021,.046,.081),V(.211,.257,.321),light),.00291+.00341*light);
    s.w.fog=Q(.021+.037*light,2.11,.943,0);
    s.w.wind=Q(.042,.027,-.011,7.671);
    s.w.grade=Q(1.016,1.011,.981,.951);
    s.w.film=Q(1,.263,.813,.0081);
    s.w.bloom=Q(.217,.063,.279,.081);
    s.w.custom[4]=Q(1.931,.151,0,0);
    s.near=.011;
    // Warm practical on the table, pool of light from the pendant, blue from the window.
    s.lamp(V(-.536,1.109,.323),0xffbc7f,.342*lamp,.217,2.761);
    s.lamp(V(-.19,2.071,.163),0xffbf72,.461*lamp,.263,4.16);
    s.lamp(V(.691,1.497,-1.046),0x77c7ed,.526+.17*light,.281,3.17);
    s.lamp(V(.43,1.039,.537),0xffc262,.0517*lamp,.16,1.317);
    s.lamp(V(-.979,1.136,-1.07),0x56adfc,.121,.243,2.513);
    s.cone(0,0,V(-.046,.771,-.021),2.261,.069,.147,.981);
    s.cone(1,1,V(0,.771,.01),1.63,.041,.127,.97);
    s.w.custom[4].w=.0064;
    s.lamp(V(-.173,1.224,.728),0xaad9ff,.131*(1-.467*light),.316,1.67);
    s.lamp(V(1.367,2.141,3.421),0xff9226,1.36,.191,3.17);
    if(light>.01f){
        s.lamp(V(-.246,1.72,.37),0xffe1bf,.463*light,.39,2.781);
        s.lamp(V(.183,1.434,-.974),0xffdda2,1.071*light,.821,3.98);
        s.w.haze.w+=light*.0034;
    }
    s.shadow(V(0,.861,-.034),1.716);
}
}
