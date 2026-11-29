#include "common.h"
struct O { char p[4]; int a; char q[0x40]; int b; int c; int d; };
extern "C" O* func_000D6550(int, int, int, int);
extern "C" void func_000D6700(void*);
extern "C" int func_006A15C8(int, int);
extern "C" O* func_00501FC0(int a, int b) {
    O* o = func_000D6550(0x54, 1, 0, 0);
    if (!o) return 0;
    int v = func_006A15C8(a, 0);
    if (!v) {
        func_000D6700(o);
        return 0;
    }
    o->d = v;
    o->a = b;
    o->b = 0;
    o->c = -1;
    return o;
}
