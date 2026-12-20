#pragma once
#include "props.h"
namespace town {
Surface signMat(int id,float energy=1){return Surface(0xffffff,.46,.18,energy).map(Facade,1,.11).texUV(Q(.992,.123,.004,id*.125+.001)).shape(Screen);}
Surface lanternText(int id,float power=1){return Surface(0xffffff,.41,.17,power).map(LanternGlyph,1,.133).texUV(Q(.123,.998,.001+.125*id,.001));}
Geo treeTop(int id,int lod){
    return assets.make("canopy"+str(id)+":"+str(lod),[&](Mesh&m){
        Random r(719+id);
        int n=lod?157:14;
        for(int j=0;j<n;j++){
            auto p=r.ball();float sc=r.range(.24,.56);
            p*=V(.85,.48,.86)*r.range(.5,1.1);
            if(lod){
                float t=r.range(.07,.27);
                v3 a=r.ball()*t;
                v3 z=norm(cross(a,p))*r.range(.11,.36);
                m.plane(p-a*.84f-z,p+a*.66f-z,p+a+z,p-a+z);
                m.flatTri(p,p+V(.12,.24,.06),p+V(.29,-.093,-.12));
            }else{
                float a=r.f()*TAU;
                m.sheet(6,5,[&](float u,float v){
                    float dy=(v-.5f)*3.12;float c=cosf(dy);
                    float ang=u*TAU;
                    return p+circle(ang+a,sinf(dy)*sc*.81,sc*c*(1+.17*cosf(ang*5+a+v*12)));
                });
            }
        }
    });
}
const Batch& planeTree(int type,bool detail){
    return cached("tree"+str(type)+":"+str(detail),[&](Batch&b){
        Random r(410+type);Surface bark=Surface(0x493223,.69).map(Basalt,.7,.54);
        Surface leaf=Surface(mix(lin(0x203326),lin(0x748854),r.range(.05f,.82f)),.61,.01).map(Moss,.8,.7).shape(Foliage);
        v3 top=V(r.range(-.53,.53),4.26,r.range(-.4,.4));
        b.rod(O,top,.176,bark,pin);
        for(int j=0;j<(detail?9:4);j++){
            float a=j*2.399f;
            auto h=circle(a,4+r.f()*1.6,r.range(.89,2.17));
            b.rod(top*r.range(.49,.86),h,.063,bark,pin);
            if(detail)for(int k=0;k<4;k++){
                v3 e=h+r.ball()*.81+Y*.48;
                b.rod(mix(top,h,.67),e,.034,bark,pin);
                b.put(treeTop(r.rint(3),1),T(e)*Ry(a+3*k)*S(.84),leaf.scale(r.range(1.1,1.99)));
            }
            b.put(treeTop(j%3,0),T(h)*Ry(a)*S(r.range(1.01f,1.9f)),leaf.scale(r.range(.71,1.4)));
        }
    });
}
void frontage(Batch&b,int k,int detail){
    Random r(k+50331);
    Surface paint=Surface(0x776f64,.52,.06).map(Plaster,.61,.58,3,1);
    Surface brick=Surface(0xa9a699,.48,.12).map(Brick,.92,.88,5,2);
    for(int j=-46;j<=46;j++){
        float z=j*24;
        Mat t=T(k*253,6.8,z)*Ry(-k*PI/2);
        float h=r.range(7.3,22.7);
        b.box(t,V(0,0.5*h,-5),V(23.9,h,15),paint);
        b.box(t,V(0,h+1.09,-4),V(22,2.2,11),brick);
        b.box(t,V(-3,h+2.6,-2),V(6,.94,4),iron);
        b.box(t,V(0,h-1.41,0),V(24.3,.61,8),brick);
        b.put(plane,t*T(0,h*.437,2.69)*S(23.41,h*.78,1),Surface(0x38413c,.29,.18,r.range(.62,2.1)).shape(Apartment,Q(.325,.29,.35,0)).texUV(Q(9,roundf(h*.238),0,0)).seedAt(j*1.64));
        if(r.yes(.37)){
            int sign=r.rint(8);
            b.box(t,V(9,h*.64,3.52),V(1.67,h*.9,1.5),black);
            b.put(plane,t*T(9,h*.64,4.31)*S(1.62,h*.86,1),lanternText(sign,r.range(1.4,3.8)));
        }
        for(int l=-1;l<=1;l++){
            float x=l*7.95f;
            float pwr=r.range(.21,1.9);
            b.box(t,V(x,2.55,2.64),V(7.62,4.8,1.31),Surface(0x593928,.45,.13,pwr).shape(FrameWindow,Q(.36,.45,.81,0)).texUV(Q(5,2,0,0)).seedAt(r.f()*33));
            b.put(cube,t*T(x,4.73,4.05)*Rx(.23)*S(7.81,.28,2.1),r.yes(.48)?timber:redWood);
            b.box(t,V(x,4.26,4.7),V(7.74,.48,.168),redWood);
            b.box(t,V(x,4.07,4.8),V(7.72,.097,.12),fire(0xffad56,pwr));
            if(r.yes(.61))b.put(plane,t*T(x,5.43,3.41)*S(7.6,1.11,1),signMat(4+r.rint(4),pwr*1.24));
        }
        // Bankside vegetation interrupts the repeats in the horizontal lights.
        if(r.yes(.81f)){
            float sc=r.range(1.05f,2.11f);
            b.add(planeTree(r.rint(3),false),T(k*222.4,7.1,z+r.range(-7,7))*Ry(r.f()*5)*S(sc));
        }
        if(detail){
            b.box(V(k*224,8.71,z),V(2.1,3.,24.4),Surface(0x364737,.65).map(Moss,.78,.51));
            b.box(V(k*226.4,25.1,z),V(.2,.16,23.85),fire(0xff7831,.35));
            for(int a=0;a<7;a++){
                b.box(V(k*226.06,26.68,z+3.426*a),V(.26,1.7,.105),iron);
                b.box(V(k*215.46,4.97,z+3.426*a),V(.52,4.2,.27),brick);
            }
        }
    }
}
const Batch& ferry(){
    return cached("ferry",[](Batch&b){
        Surface hull=Surface(0x303640,.25,.29).map(Rust,.35,.48);Surface ivory=Surface(0xfff4ca,.42,.31).map(Concrete,.27,.53);
        auto g=assets.make("junk hull",[](Mesh&m){
            m.sheet(56,8,[](float u,float v){
                float a=TAU*u;
                float taper=powf(.51+.49*cosf(a),3);
                return V((6+v*.6)*sinf(a)*(1-.53*taper),-1.02f+v*(3.34+1.03*taper),21*cosf(a)*(1+v*.059f));
            });
        });
        b.put(g,ident(),hull);
        b.put(cylinder,T(0,2.35,0)*S(5.98,.31,20),ivory);
        for(int j=0;j<3;j++){
            float y=2.52f+2.95*j;float w=10.3f-j*.63f,d=30.4f-j*3.11f;
            b.box(V(0,y,-2),V(w+.91,.35,d+1.81),ivory);
            b.box(V(0,y+1.4,-2),V(w,2.85,d),Surface(0x152735,.27,.38,1.41).shape(FrameWindow,Q(.43,.41,.92,0)).texUV(Q(14,1,0,0)).seedAt(41+j));
            for(int k:{-1,1}){
                b.box(V(k*w*.5,y+2.81,-2),V(.23,.17,d+.2),fire(0xffbc6e,2.2));
                for(int i=0;i<=17;i++)b.box(V(k*(w+1)*.5,y+.67,-2-d*.52+i*d*1.04/17),V(.057,1.26,.068),iron);
                b.box(V(k*(w+1)*.5,y+1.23,-2),V(.062,.062,d*1.04),iron);
            }
        }
        b.box(V(0,11.16,-2),V(9.71,.68,26.41),ivory);
        b.rod(V(0,11,3),V(0,17.6,3),.168,iron);
        b.orb(V(0,17.6,3),.24,fire(0xff4011,7));
        return;
    });
}
}
