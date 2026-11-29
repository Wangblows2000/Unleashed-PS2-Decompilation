#include "common.h"
struct O { char b[0x1AC]; int idx; int pad2; int x; void func_0041B2F0(); };
typedef void (O::*PM)();
extern "C" int func_001099E0(void*, int);
extern "C" void func_001099B0(void*, int, int);
extern "C" void func_0041B1A0(O* o) {
    PM tbl[1] = { &O::func_0041B2F0 };
    if (o->x != 1) {
        if (func_001099E0(o, 2) != 0) return;
        func_001099B0(o, 2, 1);
    }
    (o->*tbl[o->idx])();
}
