#include "common.h"
extern "C" void func_000F0CE0(void*, int);
struct S { char pad[0x60]; int f60, f64; };
extern "C" int func_000F0430(S* s) {
    if (s->f60 == 9) return 1;
    int n = s->f64 + 1;
    s->f64 = n;
    if (n >= 10) {
        func_000F0CE0(s, s->f60);
        s->f60 = 9;
        s->f64 = 0;
        return 1;
    }
    return 0;
}
