// Family template: if (o->b24) func_@A0@(); func_@A1@(o, a); o->w1c++; if (o->w10) while (o->w1c < o->w20 && func_@A2@(o + 0xC, o->w1c)) o->w1c++; return o.
// Names UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@();
extern "C" void func_@A1@(void* o, int a);
extern "C" int func_@A2@(void* p, int i);
struct W20O_@SELF@ { u8 p0[0xC]; u8 x0C[4]; int w10; u8 p1[8]; int w1c; int w20; u8 b24; };
extern "C" W20O_@SELF@* func_@SELF@(W20O_@SELF@* o, int a) {
    if (o->b24) func_@A0@();
    func_@A1@(o, a);
    o->w1c++;
    if (o->w10) {
        while (o->w1c < o->w20 && func_@A2@(o->x0C, o->w1c)) o->w1c++;
    }
    return o;
}
