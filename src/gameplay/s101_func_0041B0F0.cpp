#include "common.h"
struct O { char b[0x1AC]; int idx; int pad2; int x; void func_0041B260(); };
typedef void (O::*PM)();
extern "C" int func_001099E0(void*, int);
extern "C" void func_001099B0(void*, int, int);
extern "C" void func_0041B0F0(O* o) {
    PM tbl[1] = { &O::func_0041B260 };
    if (o->x != 1) {
        if (func_001099E0(o, 1) != 0) return;
        func_001099B0(o, 1, 1);
    }
    (o->*tbl[o->idx])();
}
