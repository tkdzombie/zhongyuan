#pragma once
#include "solaris.h"
namespace film {
namespace confluence {
inline void sequence(Show&s,int j){
    switch(j){
        case 0:outbound(s);break;
        case 1:headOn(s);break;
        case 2:reflected(s);break;
        case 3:cables(s);break;
        case 4:overturn(s);break;
        case 5:sounding(s);break;
        case 6:antwort(s);break;
        case 7:consecration(s);break;
        case 8:racing(s);break;
        case 9:fallingBolt(s);break;
        case 10:summon(s);break;
        case 11:coalescence(s);break;
        case 12:dragonGaze(s);break;
        case 13:span(s);break;
        case 14:whiteSun(s);break;
    }
}
}
}
