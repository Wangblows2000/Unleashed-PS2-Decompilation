#include "common.h"
extern "C" void* func_000E62E0(void* a, s32 b);
extern "C" void func_000F6280(void* a);
extern "C" void func_000F60E0(void* a);
extern "C" void* func_000E66B0(void* a);
extern "C" void func_000FCC00(void* a);
struct S25C4A0 { char pad[4]; void* f4; };
extern "C" void func_0025C4A0(S25C4A0* s) {
    func_000F6280(func_000E62E0(s->f4, 0));
    if (func_000E62E0(s->f4, 0)) {
        func_000F60E0(func_000E62E0(s->f4, 0));
    }
    if (func_000E66B0(s->f4)) {
        func_000FCC00(func_000E66B0(s->f4));
    }
}
