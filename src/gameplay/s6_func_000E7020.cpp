#include "common.h"
extern "C" int func_000E7110(void*);
extern "C" int func_000E7210(void*);
extern "C" int func_000E7290(void*);
extern "C" void func_000E7310(void*);
struct S { char pad[8]; int cnt; int mode; };
extern "C" int func_000E7020(S* s) {
    int r = 0;
    switch (s->mode) {
    case 0: r = func_000E7110(s); break;
    case 1: r = func_000E7210(s); break;
    case 2: r = func_000E7290(s); break;
    }
    func_000E7310(s);
    s->cnt++;
    return r;
}
