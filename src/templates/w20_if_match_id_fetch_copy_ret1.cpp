// Family template: if (o->w1B4 && p->w14 == o->w1B4) { p->w10 = func_@A0@(o + 0x20); func_@A1@(p->w18, o + 0xC0); } return 1. Names UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" int func_@A0@(void* p);
extern "C" void func_@A1@(void* p, void* q);
struct W20P_@SELF@ { u8 p[0x10]; int w10; int w14; void* w18; };
struct W20O_@SELF@ { u8 p[0x20]; u8 x20[0xA0]; u8 xC0[0xF4]; int w1B4; };
extern "C" int func_@SELF@(W20O_@SELF@* o, W20P_@SELF@* p) {
    if (o->w1B4) {
        if (p->w14 == o->w1B4) {
            p->w10 = func_@A0@(o->x20);
            func_@A1@(p->w18, o->xC0);
        }
    }
    return 1;
}
