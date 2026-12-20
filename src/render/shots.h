#pragma once
#include "chapter_a.h"
#include "chapter_b.h"
#include "chapter_c.h"
#include "chapter_d.h"
#include "chapter_e.h"
#include "chapter_f.h"
#include "chapter_g.h"
#include "chapter_h.h"
#include "chapter_i.h"
#include "chapter_j.h"
#include "chapter_k.h"
#include "chapter_l.h"
void stage(Show&s,float second){
    auto c=film::clock(s,second);
    switch(c.act){
        case 0:film::supper::sequence(s,c.take);break;
        case 1:film::mountain::sequence(s,c.take);break;
        case 2:film::current::sequence(s,c.take);break;
        case 3:film::descent::sequence(s,c.take);break;
        case 4:film::wandering::sequence(s,c.take);break;
        case 5:film::procession::sequence(s,c.take);break;
        case 6:film::looking::sequence(s,c.take);break;
        case 7:film::harvest::sequence(s,c.take);break;
        case 8:film::migration::sequence(s,c.take);break;
        case 9:film::confluence::sequence(s,c.take);break;
        case 10:film::benediction::sequence(s,c.take);break;
        case 11:film::dawn::sequence(s,c.take);break;
        default:break;
    }
}
