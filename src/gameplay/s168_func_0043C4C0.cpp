#include "common.h"
struct P { int a; int b; };
extern "C" int func_00119AD0(int k);
extern "C" void func_0043A6B0(void* s);
extern "C" int func_0043C4C0(void* s, int k) {
    P p;
    p.a = func_00119AD0(k);
    p.b = k;
    func_0043A6B0(s);
    return 0;
}
