// Six overlapping directions from the lantern's mooring. Omit the interactive prop.
#include "../render/metal.h"
#define stage featureStage
#include "../render/shots.h"
#undef stage
void stage(Show&s,float second){
    using namespace film;
    using namespace film::current;
    int index=int(second*24+.5);
    const float t=43.f/24.f;
    film::clock(s,80.f+t);
    overture(s,.997,.353);
    s.w.water.z=.649;
    s.w.fog=Q(.0083,5,.331,1);
    s.w.haze=Q(.027,.061,.094,.0063);
    s.w.bloom=Q(.237,.038,.436,.096);
    s.w.custom[4]=Q(1.681,.061,0,.011);
    s.w.ocean=Q(3.391,1.014,.132,1.149);
    s.w.grade=Q(.963,1.01,1.068,.924);
    s.near=.004f;
    auto center=V(-96+.374*t,0,119-1.041*t);
    v3 point0=center+Y*.236;
    float theta=TAU*index/6.f;
    v3 toward=V(sinf(theta),0,-cosf(theta));
    s.look(point0,point0+toward,79,0,.724,.00581);
    s.master=1;
    s.shadow(center,3.77,11);
    nearby(s,center,t,703,.932,1.64);
    s.b.add(cityBanks(0));
    bankLights(s,s.t);
    s.b.add(city::crossing(0));
    s.w.lens.w=0;
    s.w.film.y=0;s.w.film.z=0;s.w.film.w=.001;
    s.shutter=0;
}
#include "../render/main.mm"
