#pragma once
#include "landing.h"
namespace patter {
// Elm boughs above the sill, mounted on a support outside the window. Their
// soft shadow extends into the dining room, across the bowls and the print.
inline const Batch& spray(int k){
    return cached("rain on the eaves"+str(k),[&](Batch&b){
        auto leaf=assets.make("lanceolate",[&](Mesh&m){
            m.sheet(9,8,[](float u,float v){
                float y=u*2.-1.f;
                float x=.044*powf(max(.00001f,sinf(v*PI)),.766f)*y;
                return V(x,.149*v,.014*sq(y)+.046*v*v-.037*v);
            });
        });
        Random r(931+k*637);
        auto dark=Surface(0x604d36,.623,.03).map(Teak,.873,.541,1,3);
        auto fresh=Surface(0x879645,.56,.03).map(Moss,.637,.441).shape(Foliage);
        auto moss=Surface(0x3a541b,.56,.03).map(Moss,.637,.441).shape(Foliage);
        for(int j=0;j<14;j++){
            auto p=r.ball()*V(.941,.336,.513)+Y*.23f;
            auto d=r.ball();v3 last=O;
            for(int i=1;i<13;i++){
                float t=i/12.f;
                auto a=p*t+d*(.116f*t*t)+Y*(.113*sin(PI*t)-.091*t*t);
                b.rod(last,a,.0073-.0056*t,dark,pin);
                if(i>=4)for(int side:{-1,1}){
                    auto axis=norm(r.ball()+norm(a-last)*.671f);
                    auto m=T(a)*faceY(axis)*Ry(r.f()*TAU)*S(r.range(.661,1.184));
                    b.put(leaf,m,(r.yes(.33)?fresh:moss).scale(r.range(.73,1.17)));
                }
                last=a;
            }
        }
    });
}
inline void leaves(Show&s,float t){
    // Thin leaf clusters interrupt the key without crossing the flight path.
    for(int j=0;j<8;j++){
        auto root=T(V(2.711,3.641,-5.713));
        auto p=V(2.937-.641*j,3.187+.291*sin(3.6*j)-.179*sin(j),-5.713-.117*j);
        s.b.rod(point(root),p,.021,home::brown,pin);
        s.b.add(spray(j%4),T(p)*Ry(.917*j+.081*sin(t*1.77+j*2.17))*Rx(1.173+.14*cos(j+t*.71))*Rz(.131*sin(t*.923+j))*S(.917+.173*sin(j)));
    }
}
}
