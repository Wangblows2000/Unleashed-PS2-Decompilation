// Family template: if (o->p) { func_@A0@(o->p); o->p = 0; } (word at +@N0@). Names UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p);
struct W20O_@SELF@ { u8 pad[@N0@]; void* p; };
extern "C" void func_@SELF@(W20O_@SELF@* o) {
    if (o->p) { func_@A0@(o->p); o->p = 0; }
}
