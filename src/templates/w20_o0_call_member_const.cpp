// Family template (-O0): func_@A0@(&o->x(+0x@N0@ literal below), 0). Names UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@A0@(void* p, int v);
struct W20O_@SELF@ { u8 p[@N0@]; u8 x[4]; };
extern "C" void func_@SELF@(W20O_@SELF@* o) {
    func_@A0@(o->x, 0);
}
