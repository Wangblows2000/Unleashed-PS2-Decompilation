// Family template: o->pm = D_PMF; if (o->pm) (o->*(o->pm))(); with pm at +0x7B8 (literal). Names UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
struct W20O_@SELF@;
typedef void (W20O_@SELF@::*W20PM_@SELF@)();
extern "C" W20PM_@SELF@ D_@A0@;
struct W20O_@SELF@ { u8 pad[0x7B8]; W20PM_@SELF@ pm; };
extern "C" void func_@SELF@(W20O_@SELF@* o) {
    o->pm = D_@A0@;
    if (o->pm) (o->*(o->pm))();
}
