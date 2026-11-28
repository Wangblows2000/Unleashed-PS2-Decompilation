// Family template: o->a = 0; o->pm = D_PMF; if (o->pm) (o->*(o->pm))(); where a is the word at +0x67C and pm the pointer-to-member at +0x7B8 (literal offsets).
// Names UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
struct W20O_@SELF@;
typedef void (W20O_@SELF@::*W20PM_@SELF@)();
extern "C" W20PM_@SELF@ D_@A0@;
struct W20O_@SELF@ { u8 pad[0x67C]; u32 a; u8 pad2[0x7B8 - 0x67C - 4]; W20PM_@SELF@ pm; };
extern "C" void func_@SELF@(W20O_@SELF@* o) {
    o->a = 0;
    o->pm = D_@A0@;
    if (o->pm) (o->*(o->pm))();
}
