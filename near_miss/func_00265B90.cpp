// near miss: 16/31, saved-register order: p gets $s4, original $s0 last
#include "common.h"
extern "C" void func_00516E40(void*, int);
extern "C" void func_00517E30(void*, int);
extern "C" void func_0067ECC8(void*, int, int);

extern "C" void func_00265B90(int* p, int a, int b, int c, int d) {
    func_0067ECC8(p, 0, a);
    p[0] = a;
    p[1] = b;
    func_00517E30(p + 2, c);
    func_00516E40(p + 5, d);
}
