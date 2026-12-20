#pragma once
#include "chapter_d.h"
void stage(Show&s,float second){
    auto c=film::clock(s,second);
    switch(c.act){
        case 3:film::descent::sequence(s,c.take);break;
        default:break;
    }
}
