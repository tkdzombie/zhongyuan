#pragma once
#include "invocation.h"
namespace film {
namespace harvest {
using namespace earth;
inline void beads(Show&s,const Gesture&h){
    float u=s.u,t=s.local,q=drift(u);
    float a=.196+1.051*drift(q);
    auto p=beadSite(h,7,a);
    auto c=beadSite(h,7,min(.995f,a));
    auto eye=p+path({V(.061,.137,.496),V(.117,.091,.681),V(.281,.039,.857),V(.507,.089,.947),V(.531,.119,1.037),V(.347,.093,1.163)},q);
    auto look=p+V(-.039-.109*q,.011-.019*sin(PI*u),.002);
    s.look(eye,look,54.471-3.71*ease(u),16.711-22.17*coast(u),len(eye-p),.0041+.00317*u);
    s.near=.002;
    s.shadow(c,1.41,5.631);
    s.w.custom[4]=Q(1.791,.044,0,.021);
    s.lamp(p+V(-.041,.151,.217),0xffd784,.039,.071,.831);
    s.lamp(p+V(.164,.111,-.141),0x84eaff,.061,.061,.813);
    s.shutter=.344;
}
inline void plume(Show&s,const Gesture&h){
    float u=s.u,q=drift(u);
    auto bird=point(h.head,V(.207,1.333,.717));
    auto flower=point(h.head,V(0,1.161,.61));
    auto crest=point(h.head,V(-.693,1.231,.497));
    v3 e=path({V(1.517,.667,1.071),V(1.067,.917,1.393),V(.396,1.241,1.677),V(-.471,1.463,1.997),V(-1.19,1.656,2.49),V(-1.761,1.141,3.137)},q);
    v3 p=point(h.head,path({V(.53,.801,.487),V(.361,1.133,.529),V(.183,1.225,.607),V(.031,1.218,.41),V(-.11,1.143,.269),V(-.171,1.129,.141)},q));
    auto eye=point(h.head,e);
    float focus=len(eye-mix(point(h.head,V(.531,.914,.529)),mix(bird,flower,ss(u,.439,.77)),ss(u,0,.431)));
    s.look(eye,p,44.67+12.74*q,-5.17+11.91*ease(u),focus,.0091+.0077*q);
    s.shadow(flower,2.876,7.41);
    s.w.custom[4]=Q(2.117,.121,0,.021);
    s.lamp(flower+V(.647,.413,.583),0xffde94,.341,.157,2.96);
    s.lamp(crest+V(-.431,.417,.714),0xff9d3e,.64,.185,3.119);
    s.shutter=.51;
}
inline void countenance(Show&s,const Gesture&h){
    float u=s.u,q=drift(u);
    v3 eye=point(h.head,path({V(-.918,.171,1.083),V(-.831,.113,1.217),V(-.673,.091,1.539),V(-.347,-.113,1.919),V(.137,-.313,2.147),V(.453,-.411,2.783)},q));
    auto p=point(h.head,path({V(-.171,.181,.476),V(-.091,.187,.467),V(-.047,.191,.486),V(.014,.153,.471),V(.031,.141,.414),V(.041,.154,.316)},q));
    auto focus=point(h.head,V(-.177+.187*ss(u,.313,.853),.224,.477+.047*q));
    s.look(eye,p,43.94+3.76*q,-4.14+5.13*ss(u,-.21,.891),len(focus-eye),.0083+.0031*u);
    s.shadow(focus,1.614,5.471);
    s.w.custom[4]=Q(1.319,.097,0,.014);
    auto sun=point(h.head,V(-.763,.611,1.136));
    s.lamp(sun,0xffb65c,.074+.077*ss(u,.53,.94),.237,1.971);
    s.shutter=.494;
}
inline void unseal(Show&s,const Gesture&h){
    float u=s.u,q=coast(u,.391),r=ss(u,.029,.481);
    auto eye=path({V(2.14,-1.863,5.417),V(1.437,-2.167,6.717),V(-.941,-2.173,8.23),V(-3.661,-2.473,10.616),V(-4.613,-2.687,12.731),V(-2.713,-2.639,14.49),V(.691,-2.413,16.417)},q);
    auto target=path({V(.131,-.317,.731),V(.061,-.493,.491),V(.167,-.743,0),V(.031,-.899,-.114),V(-.041,-1.041,-.041)},q);
    float focus=len(eye-mix(V(0,0,.241),sigil(h),.267f));
    s.look(eye,target,49.41+17.79*r-4.81*q,6.317*cos(PI*q)*sq(1-u)-3.433*sin(q*5.39),focus,.031);
    s.shadow(V(0,-1.43,0),9.63);
    s.w.custom[4]=Q(1.716,.471,0,.015);
    swept(s,h,1);
    vibration(s,.453*hit(h.b,44,.714,.13),.941);
    s.shutter=.53;
}
inline void palms(Show&s,const Gesture&h){
    float u=s.u,q=drift(u),b=s.beat;
    auto k=sigil(h);
    auto center=point(h.palms,V(0,.317,.133));
    v3 eye=path({V(-.913,1.171,1.414),V(-.847,1.134,1.041),V(-.333,1.114,1.15),V(.747,.981,1.394),V(1.187,.673,1.611),V(1.531,.416,1.516)},q);
    eye+=mix(center,k,.531f);
    auto target=k+V(.031-.047*u,-.019+.079*ss(b,51.514,52.711),.013);
    float focus=len(eye-k);
    s.look(eye,target,49.113+4.81*q,-7.31+13*ease(u),focus,.009+.006*q);
    s.shadow(k,2.517,6.713);
    s.w.custom[4]=Q(2.041,.099,0,.017);
    s.w.key.w*=.871;
    s.shutter=.459;
    s.near=.011;
}
inline void draught(Show&s,const Gesture&h){
    float u=s.u,q=drift(u);
    auto bird=sigil(h);
    auto eye=path({V(3.867,-.497,5.621),V(2.643,-1.764,6.314),V(.716,-1.443,6.913),V(-1.471,-.671,6.743),V(-3.13,.319,6.471),V(-4.749,.917,5.231),V(-5.961,1.37,3.113)},q);
    auto target=mix(bird,V(.014,-.329,.741),ss(u,-.11,.57));
    target=mix(target,V(.019,-1.014,1.831),ss(u,.471,1.03));
    float focus=len(eye-mix(bird,point(h.head,V(0,.129,.498)),.713*ss(u,.039,.621)));
    s.look(eye,target,59.631+11.17*sin(PI*u),-4.73+11.39*q-12.71*sin(u*PI),focus,.033);
    s.shadow(V(0,-1.26,.731),8.677);
    s.w.custom[4]=Q(1.811,.171,0,.017);
    s.shutter=.493;
    swept(s,h,1);
    vibration(s,.36*throb(h.b,{56,59.5,62,63.5},.71),1.13);
}
void sequence(Show&s,int j){
    if(j==0)radicle(s,s.u);
    if(j==1){shootUp(s,s.u);ochre(s);}
    if(j==2)rushWind(s,s.u);
    if(j>=3){
        Gesture h(s.beat);
        sanctum(s,h,j);
        if(j==3)beads(s,h);
        if(j==4)plume(s,h);
        if(j==5)countenance(s,h);
        if(j==6)unseal(s,h);
        if(j==7)palms(s,h);
        if(j==8)draught(s,h);
    }
    microSway(s,j==3?.136:.419,.893);
}
}
}
