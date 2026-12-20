#pragma once
#include "props.h"
namespace town {
const Surface steelEdge=Surface(0x929dab,.267,.826,.006).map(Flake,.12,.243);
const Surface blackEdge=Surface(0x1e2431,.381,.71,.016).map(Rust,.347,.493);
const Surface curtainWall=Surface(0x252e34,.184,.636,.71);
const Surface mastRed=fire(0xff2308,6.74);
const Surface trimTube=fire(0x6fdfff,1.456);
inline Mat twinBase(int i){
    return i==0?T(-288,0,143):i==1?T(-292,0,211):T(-356,0,157);
}
void highrises(Batch&b,int detail){
    Random rng(57239);
    for(int i=0;i<3;i++){
        Mat r=twinBase(i);
        int floors=i==0?72:i==1?61:65;
        float floor=3.896;
        float h=floors*floor;
        float w=i==2?16:25,d=i==2?15:23,t=i==2?6:8;
        auto tube=i==0?trimTube:i==1?fire(0xffb463,1.776):fire(0x73a3fe,1.584);
        v3 corner[]={V(-w+t,0,d),V(w-t,0,d),V(w,0,d-t),V(w,0,-d+t),V(w-t,0,-d),V(-w+t,0,-d),V(-w,0,-d+t),V(-w,0,d-t)};
        for(int j=0;j<8;j++){
            v3 a=corner[j],z=corner[(j+1)%8];
            v3 axis=norm(z-a),normal=cross(axis,Y);
            float length=len(z-a);
            Mat wall=r*basis(axis,Y,normal,(a+z)*.5f);
            int cols=max(4,int(round(length/1.594f)));
            auto material=curtainWall.emit(rng.range(.29,1.046)).shape(FacadeGlass,Q(.483,.417,.331+(.065*sin(i*7+j)),1)).texUV(Q(cols,floors,0,0)).seedAt(5.37*i+3.68*j);
            b.put(plane,wall*T(0,h*.5,0)*S(length+.013,h,1),material);
            b.box(wall,V(0,h+.8,0),V(length,1.68,.95),steelEdge);
            b.box(wall,V(0,h+.98,.59),V(length,.37,.125),tube);
            for(int k:{-1,1}){
                b.box(wall,V(k*length*.5,h*.5,.037),V(.51,h+2.97,.774),steelEdge);
                b.box(wall,V(k*length*.5,h*.5,.451),V(.101,h+.96,.067),tube);
            }
            if(detail){
                for(int k=1;k<cols;k++){
                    float q=length*(k*1.f/cols-.5);
                    bool strut=k%4==0;
                    b.box(wall,V(q,h*.5,.083),V(strut?.15:.067,h,strut?.61:.241),strut?steelEdge:blackEdge);
                    if(strut){
                        float m=rng.range(7,101);
                        b.box(wall,V(q,h-m*.5,.39),V(.067,m,.041),tube);
                    }
                }
            }
            for(int k=detail?0:3;k<floors;k+=detail?1:6){
                float y=k*floor;
                int ring=k%21;
                b.box(wall,V(0,y,.077),V(length,.337,.334),blackEdge);
                b.box(wall,V(0,y-.247,.067),V(length,.059,.411),steelEdge);
                if(ring==13||ring==14){
                    b.box(wall,V(0,y+1.96,.14),V(length,3.87,.31),blackEdge);
                    b.box(wall,V(0,y+.29,.463),V(length,.143,.093),tube);
                    if(detail)for(int l=1;l<16;l++)b.box(wall,V(0,y+.217*l+.347,.421),V(length,.092,.27),steelEdge);
                }
            }
        }
        b.box(r,V(0,h-.191,0),V(w*1.87,.64,d*1.933),blackEdge);
        b.box(r,V(0,h+3.216,0),V(w*1.098,6.64,d*1.211),steelEdge);
        b.box(r,V(0,h+6.614,0),V(w*1.143,.411,d*1.259),tube);
        for(int a:{-1,1}){
            float m=9.431+abs(i-1)*13.13;
            b.box(r,V(w*.49*a,h+6+m*.5,1.2),V(.384,m,.384),steelEdge);
            b.box(r,V(w*.49*a,h+6+m,1.2),V(.51,.91,.51),mastRed);
        }
    }
    Mat m=T(-290,138.66,177);
    b.box(m,O,V(25.5,1.34,29),blackEdge);
    b.box(m,V(0,6.473,0),V(23.348,.683,29),blackEdge);
    for(int k=-3;k<=3;k++){
        b.box(m,V(3.211*k,6.814,0),V(.193,.317,29),steelEdge);
        if(k<3)b.box(m,V(3.211*k+1.601,6.913,0),V(2.929,.15,27.74),Surface(0x248ab1,.114,.39,.339).shape(FrameWindow,Q(.477,.472,.931,0)).texUV(Q(2,14,0,0)));
    }
    for(int i:{-1,1}){
        b.box(m,V(i*11.47,6.811,0),V(.109,.307,29),trimTube);
        b.box(m,V(i*11.47,7.411,0),V(.079,.079,29),steelEdge);
        for(int k=-6;k<=6;k++)b.box(m,V(i*11.47,7.134,k*2.39),V(.084,.739,.067),steelEdge);
        b.box(m,V(i*12.773,.147,0),V(.223,.174,29),trimTube);
        b.box(m,V(i*11.1,3.741,0),V(.51,5.72,29),Surface(0x184057,.21,.66,.766).shape(FrameWindow,Q(.413,.441,.753,0)).texUV(Q(12,1,0,0)));
        for(int j=-2;j<2;j++)b.beam(point(m,V(i*12.091,.74,j*6.431)),point(m,V(i*11.42,6.6,(j+1)*6.431)),.46,.74,steelEdge);
    }
}
}
