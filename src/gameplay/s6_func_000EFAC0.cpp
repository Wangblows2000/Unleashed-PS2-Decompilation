#include "common.h"
extern "C" void* func_000E62E0(void*, int);
extern "C" void func_000F60E0(void*);
extern "C" void* func_000DEC80();
extern "C" void func_000D9370(void*, void*);
extern "C" void* func_000E66B0(void*);
extern "C" void func_000D9510(void*);
extern "C" void func_000D94F0();
extern "C" void func_000FCC00(void*);
extern "C" void func_000D9500();
struct S { int p0; void* f4; };
extern "C" void func_000EFAC0(S* s) {
    if (func_000E62E0(s->f4, 0)) {
        func_000F60E0(func_000E62E0(s->f4, 0));
        func_000D9370(s, func_000DEC80());
    }
    if (func_000E66B0(s->f4)) {
        func_000D9510(func_000DEC80());
        func_000D94F0();
        func_000FCC00(func_000E66B0(s->f4));
        func_000D9500();
    }
}
