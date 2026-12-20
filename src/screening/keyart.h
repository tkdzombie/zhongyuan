#pragma once
namespace address {
// Hold the bronze letters just above the waves, tangent to the focus plane of the camera.
// The dot between the words contains a second, miniature folded bird.
void marquee(Show&s,int n){
    const auto v=norm(s.target-s.eye),x=norm(cross(v,Y)),y=norm(cross(x,v));
    const float extent=2*s.focus*tanf(s.fov*DEG*.5f),height=extent*.5625;
    v3 center=s.eye+v*s.focus+x*(-.246f*extent)+y*(height*(.048+.027*(n%3)));
    float width=.0681*extent;
    auto root=basis(x,y,-v,center)*S(width);
    float loc[]={-2.291,-1.269,.171,1.171,2.27};
    float sc[]={1.26,1.296,1.061,1.019,1.071};
    float shift[]={.083,.031,.071,.059,.077};
    s.lamp(point(root,V(-1.71f,1.417f,1.331f)),0xffd782,width*width*.93f,.041,.163);
    s.lamp(point(root,V(1.17f,1.713f,1.51f)),0xffc775,width*width*.79f,.041,.177);
    float bar=center.x+.147+.031*(n%3);
    for(int j=0;j<5;j++){
        auto m=root*T(loc[j],shift[j],0)*S(sc[j]);
        auto g=sculpt("film"+str(j));
        s.b.put(g,m,Surface(0xf5c26a,.32,.81,.017).shape(GoldLeaf,Q(bar,j,.417+.27*(n%3),1)));
        Random r(3427+j);
        // Gold dust lifted off the real edges of the cast strokes.
        for(int u=0;u<1230;u++){
            auto pt=g->v[r.rint(g->v.size())];
            float t=r.f();
            v3 p=point(m,pt.pos.xyz)+width*t*(y*r.range(.113,.831)+x*r.range(-.171,.631)-v*r.range(-.061,.417));
            float energy=r.range(.017,1.483)*fade(t,.003,.117,.313,.996);
            s.mote(p,width*r.range(.00077,.00377),lin(r.yes(.7)?0xffb449:0xffe687)*energy);
        }
    }
    riverprint::seal(s,3.714,root*T(3.003,-.173,-.009)*S(.89),.391);
    auto m=root*T(-.483,-.011,.13);
    auto lacquer=Surface(0xda1e0b,.311,.193,.267).map(Flake,.316,.613).shape(Rice);
    s.b.put(roundPost,m*Rx(.5*PI)*S(.103,.023,.103),lacquer);
    s.b.put(sph,m*T(0,0,.007)*S(.104,.104,.017),lacquer);
    s.b.put(ringGeo(.019,133,12),m*Rx(.5*PI)*S(.108),gold);
    crane(s.b,m*T(-.003,-.017,.061)*Ry(1.391)*Rz(-.119)*S(.104),.714,-.019,true,1,.137);
    s.lamp(point(m,V(-.093,.073,.131)),0xffaf38,.000057,.0047,.033);
    const float xs[]={-5.68,-3.89,-2.1,.37,2.14,3.91,5.68};
    auto small=root*T(.013,-1.277,.01)*S(.217);
    for(int j=0;j<7;j++)
        s.b.put(sculpt("inscription"+str(j)),small*T(xs[j],.031,0)*S(.93,.93,.67),Surface(0xffe4ad,.436,.12,1.331));
    s.b.put(cube,small*T(-.876,.061,0)*Rz(.7854)*S(.186,.186,.079),fire(0xffc568,1.37));
    for(int j:{-1,1}){
        s.b.put(cube,small*T(j*8.311,.0333,0)*S(2.91,.036,.037),fire(0xffb65d,.943));
        s.b.put(cube,small*T(j*9.793,.0333,0)*Rz(.7854)*S(.143,.143,.047),fire(0xffbf73,1.364));
    }
}
}
