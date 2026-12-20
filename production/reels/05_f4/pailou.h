#pragma once
#include "temple.h"
namespace du {
const Batch& pailou(int id,int lod=1){
    // Five bays, three hipped roofs. Human-sized sign under the central bracket row.
    return cached("pailou"+str(id)+" lod"+str(lod),[&](Batch& b){
        auto column=lod?roundPost:pin;
        for(int j:{-1,1}){
            for(int i=0;i<2;i++){
                float x=j*(i?7.921:3.882);
                float height=i?6.391:8.784;
                Mat m=T(x,0,0);
                b.put(column,m*T(0,height*.5,0)*S(.354,height,.354),lacquer);
                b.box(m,V(0,.368,0),V(1.517,.741,1.31),bluestone);
                b.box(m,V(0,.797,0),V(1.381,.191,1.291),granite);
                b.put(post,m*T(0,1.183,0)*S(.642,.757,.642),tumbled);
                b.put(post,m*T(0,1.63,0)*S(.443,.318,.443),patina);
                if(lod>=1){
                    b.add(brackets(lod>1?2:1),m*T(0,height-1.847,0)*S(1.181,1.33,.828));
                    b.put(post,m*T(0,height-1.78,0)*S(.457,.729,.457),scroll(.611,.186));
                    b.put(post,m*T(0,height-2.209,0)*S(.493,.103,.493),gilt);
                    b.put(post,m*T(0,height-2.613,0)*S(.418,.173,.418),patina);
                }
                for(int k:{-1,1}){
                    b.box(m*T(0,1.229,k*.793)*Rx(-k*.437),O,V(.297,2.737,.31),teal);
                    b.box(m,V(0,.293,k*1.231),V(.919,.597,.961),granite);
                }
            }
            float w=j*5.711;
            b.box(V(w,5.446,0),V(4.612,1.277,.517),lacquer);
            b.box(V(w,5.633,.161),V(4.71,.673,.283),scroll(.889,.137,.36));
            b.box(V(w,4.947,0),V(5.17,.263,.841),teal);
            b.box(V(w,4.789,0),V(5.18,.086,.864),gilt.emit(.391));
            b.add(Roof(3.23,1.781,1.341,lod,false,1.14).all(),T(w,6.28,0));
            b.add(lampSet(lod,0),T(j*5.722,3.671,.02)*S(1.164),1);
            b.add(lampSet(lod,0),T(j*3.174,5.117,.057)*S(1.164),.961);
        }
        for(float h:{6.561f,7.81f,8.337f}){
            b.box(V(0,h,0),V(9.982,.467,.757),teal);
            b.box(V(0,h-.211,0),V(10.234,.127,.894),gilt);
            b.box(V(0,h+.041,0),V(9.973,.215,.813),scroll(1.546,.047));
        }
        b.box(V(0,7.227,0),V(7.91,1.169,.36),scroll(1.768,.291,.253));
        for(int j:{-1,1}){
            Mat m=Ry(j<0?PI:0);
            plaque(b,m*T(0,7.107,.717)*S(1.463),id,.956,lod);
            if(j>0)b.add(lampSet(lod,1),T(0,5.351,j*.061)*S(.847),1.241);
        }
        b.add(Roof(5.689,2.233,1.953,lod,false,1.32).all(),T(0,8.741,0));
    });
}
}
