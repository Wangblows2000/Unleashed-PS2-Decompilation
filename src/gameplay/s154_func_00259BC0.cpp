#include "common.h"
struct L { int a; int v; int c; int d; };
extern "C" void func_001F5340(L*);
extern "C" void SquirrelObject_Destruct(L*, int);
extern "C" bool func_00259BC0() {
    L l;
    func_001F5340(&l);
    bool r = (l.v == 0x01000001);
    SquirrelObject_Destruct(&l, -1);
    return !r;
}
