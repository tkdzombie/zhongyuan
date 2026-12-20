#pragma once
#include "spoonful.h"
namespace film {
namespace dawn {
inline void brooch(Show&s){
    float t=s.t-440,u=s.u,q=drift(u);
    auto pin=V(-.221,.7641,-.0617);
    auto n=negative();
    auto faces=point(n,V(.001,.011,.009));
    auto paper=point(n,V(.013,-.054,.006));
    auto lift=ss(q,.096,.79);
    auto aim=mix(pin+V(.003,-.003,-.003),paper,ss(q,.071,.623));
    aim=mix(aim,faces,ss(q,.436,.921));
    auto eye=path({V(-.153,.871,.033),V(-.159,.867,.067),V(-.17,.856,.081),V(-.189,.861,.103),
        V(-.231,.877,.136),V(-.263,.911,.141),V(-.279,.951,.137),V(-.291,.967,.153),
        V(-.297,.976,.177)},q);
    auto focus=mix(pin,mix(paper,faces,ss(q,.533,.891)),ss(q,.221,.516));
    s.look(eye,aim,39.91+4.33*lift-7.53*sinf(q*PI),-6.31+7.47*q,len(eye-focus),.00231+.00171*sin(q*PI));
    lay(s,t,1,false,.367);
    answer(s,t);keepsake(s,t);
    s.w.steamPower.y=.006;
    s.w.fog=Q(.063,1.81,.169,0);
    s.w.key.w=1.016;
    s.w.custom[4]=Q(1.961,.044,0,.0094);
    s.w.bloom=Q(.229,.064,.277,.136);
    s.shadow(aim,.791+q*.277,11.17);
    s.lamp(V(-.211,1.06,.217),0xffce85,.139,.171,1.41);
    s.lamp(V(-.517,1.174,.141),0x91d4ff,.043,.117,1.03);
    float light=hit(s.beat,27.,.37,.31);
    auto spark=pin+V(.001,-.00091,-.0009);
    glow(s,spark,.013,0xffab31,.316*light);
    s.mote(spark,.000193,V(1.33,.68,.313)*light,1,7,X*.0437);
    dustIn(s,V(-.33,.903,-.137),V(.47,.43,.37),167,.000529,0xffedb1,.89,713,.037);
    microSway(s,.31,.77);
}
inline void unoccupied(Show&s){
    float t=s.t-440,q=drift(s.u);
    auto a=V(.013,.908,-.891);
    auto p=backToRice(t);
    auto eye=path({V(-.293,.939,.913),V(-.177,.971,1.143),V(-.011,1.046,1.419),
        V(.133,1.101,1.644),V(.217,1.153,1.77)},q);
    auto subject=path({V(-.046,.861,-.341),V(-.033,.884,-.376),V(-.043,.933,-.441),V(-.023,.971,-.517)},q);
    auto focus=mix(p,a,ss(q,.171,.831));
    s.look(eye,subject,59.13+6.71*q,1.09-.91*q,len(eye-focus),.0121+.0076*sin(PI*q));
    lay(s,t,2,false,.813);
    s.w.steamPower.y*=.031;
    answer(s,t);keepsake(s,t);
    s.shadow(V(.0,1.18,-.461),2.471,17);
    s.w.fog=Q(.0987,1.411,.619,.167);
    s.w.key=Q(7.741,3.917,1.717,.789);
    s.w.bloom=Q(.251,.027,.313,.117);
    s.w.haze.rgb=V(.366,.291,.176);
    s.w.custom[4]=Q(2.071,.137,0,.0087);
    s.w.custom[29].z=.07;
    s.w.wind.w=5.67;
    s.lamp(V(.436,1.817,-1.71),0xffbe77,1.571,.471,3.31);
    dustIn(s,V(.216,1.236,-.771),V(1.69,1.44,2.13),437,.00117,0xffcb7c,1.191,721,.037);
    microSway(s,.19,.917);
    s.master=1-.996*ss(s.u,.721,1.);
}
}
}
