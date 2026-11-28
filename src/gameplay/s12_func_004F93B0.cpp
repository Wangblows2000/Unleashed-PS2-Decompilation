#include "common.h"
extern "C" void func_004FA380(void* s, int a);
extern "C" u8 D_00873A00;
struct S12L { char pad[0xB0]; void (*fn)(); };
extern "C" void func_004F93B0(S12L* s) {
    if (D_00873A00) {
        if (s->fn) s->fn();
        func_004FA380(s, 1);
    }
}
