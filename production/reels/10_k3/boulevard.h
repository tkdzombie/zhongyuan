#pragma once
#include "patter.h"
namespace home {
inline Mat road(){return T(0,-16.91,-32.1)*Ry(-.194);}
inline const Batch& marketRow(){
    return cached("the first buses below the LRT",[](Batch&b){
        Random r(4813);
        auto rain=Surface(0x333943,.237,.183).map(Concrete,.731,.097,31.,3.7);
        auto white=Surface(0xd9dfd3,.422,.059).map(Flake,.39,.19);
        auto yellow=Surface(0xffb51b,.499,.146).map(Flake,.317,.351);
        auto pavement=Surface(0x858784,.517,.11).map(Pavement,.71,.41,23,1);
        b.box(V(0,-.417,-6.71),V(611,.621,441),stonework.texUV(Q(91,81,0,0)));
        b.box(V(0,-.051,-.016),V(267,.111,31.13),rain);
        b.box(V(0,.11,0),V(265,.213,3.13),sill.texUV(Q(26,1,0,0)));
        b.box(V(0,.219,0),V(264,.041,2.87),Surface(0x293b19,.617,.056).map(Moss,.71,.446,69,1));
        for(int side:{-1,1}){
            b.box(V(0,.109,side*18.11),V(311,.197,5.21),pavement);
            b.box(V(0,.014,side*1.913),V(264,.016,.147),yellow);
            b.box(V(0,.012,side*14.27),V(264,.013,.113),white);
            for(int j=-32;j<33;j++){
                if(abs(j-1)<2)continue;
                for(int k=0;k<2;k++)b.box(V(4.13*j,.009,side*(6.01+4.06*k)),V(1.93,.011,.127),white);
            }
            for(int j=-15;j<=15;j++){
                float x=j*7.79-.611;
                auto row=T(x,.141,side*21.413)*Ry(side<0?0:PI);
                float a=r.range(6,15);
                auto plaster=Surface(j%3==0?0xb8805d:0x9e9284,.61,.019).map(Brick,.79,.609,2,3);
                b.box(row,V(0,a*.5,-5.3),V(7.74,a,10.61),plaster);
                b.box(row,V(0,a+.123,-5.33),V(8,.264,10.931),sill.texUV(Q(2,3,0,0)));
                b.box(row,V(0,a+.381,-5.77),V(3.91,.61,3.116),plaster);
                b.box(row,V(0,a+.716,-5.77),V(4.11,.17,3.376),sill);
                b.box(row,V(0,1.64,.019),V(7.16,3.117,.146),Surface(0x102633,.113,.517,.219).shape(FrameWindow,Q(.46,.44,.611,0)).texUV(Q(4,1,0,0)));
                b.put(plane,row*T(0,3.68,.19)*S(7.317,.963,1),town::signMat(abs(j+17)%8,.517));
                auto awning=j%4==0?oldRed:chipped;
                b.box(row*Rx(-.231),V(0,2.317,1.63),V(7.53,.087,1.51),awning);
                for(int n=0;n<9;n++)b.box(row*Rx(-.231),V(n*.859-3.44,2.38,1.63),V(.34,.017,1.52),sill);
                for(int k=0;k<(a-6)/2.97;k++){
                    auto g=Surface(0x162834,.191,.461,.183).shape(Apartment,Q(.397,.361,.514,0)).texUV(Q(4,1,0,0)).seedAt(j+271*k);
                    b.put(plane,row*T(0,5.47+k*2.97,.051)*S(6.93,2.56,1),g);
                    b.box(row,V(0,4.417+k*2.97,.179),V(7.79,.137,.471),sill);
                    if(j%2)b.add(airUnit(0),row*T(2.796,4.87+k*2.97,.314));
                }
                if(abs(j)<9){
                    b.add(town::planeTree(1+abs(j+side)%5,true),T(x+r.range(-1,2),.1,side*17.1)*S(1.317));
                    b.rod(V(x,.14,side*15.61),V(x,7.741,side*15.61),.079,steel);
                    b.rod(V(x,7.741,side*15.61),V(x,8.217,side*13.47),.047,steel);
                    b.box(V(x,8.217,side*13.47),V(.451,.187,1.31),sill);
                }
            }
            for(int k=0;k<14;k++)b.box(V(5.11,.016,side*(2+k*.906)),V(4.711,.017,.473),white);
            for(int j=0;j<13;j++)b.box(V(j*2.71-15.17,.216,side*18.11),V(2.4,.019,.163),yellow);
        }
        for(int x=-9;x<=9;x++){
            float h=r.range(9,14);
            city::building(b,T(x*14.41,-1.77,-41.17),12.737,14.41,h,x%2?3:4,x+371,1,.193);
            b.add(town::planeTree(abs(x+1)%5,true),T(6.7*x,.16,-34.17)*S(1.03));
        }
        for(int j=0;j<41;j++){
            float x=j*2.31-49.133;
            auto m=T(x,.246,0)*Ry(r.f()*TAU);
            for(int k=0;k<5;k++)
                b.put(town::treeTop(j%3,1),m*T(.12,.616,.191)*Ry(k*1.094)*S(1.31,1.14,1.11),Surface(0x34431a,.621).map(Moss,.71,.631).shape(Foliage));
        }
    });
}
inline void avenue(Show&s,float t){
    s.b.add(marketRow(),road());
    Random r(17651);
    for(int h:{-1,1})for(int k=0;k<3;k++){
        float speed=11.41-1.311*k;
        for(int j=-4;j<=4;j++){
            float x=j*16.31+r.range(-3.17,4.13)+h*(t-3.11)*speed;
            int shade=r.rint(6);
            auto m=road()*T(x,.03,h*(4.16+4.09*k))*Ry(h>0?0:PI);
            s.b.add(city::miniCar(shade,1),m,.211);
        }
    }
    for(int i=0;i<38;i++){
        int k=i%2?1:-1;
        int dir=i%3?1:-1;
        float x=r.range(-33,33)+dir*1.13*t;
        float z=k*r.range(16.31,19.71);
        auto m=road()*T(x,.197,z)*Ry(dir*1.571);
        folk::Actor a{(i%3)?folk::Courier:folk::Visitor,0,141+i};
        a.walk=.917;a.step=t*.87+.18*i;a.nod=.163;
        folk::walk(s,m,a);
    }
}
}
