#include "common.h"
extern "C" void* func_0047D8A0(void);
extern "C" s8 func_0047DAA0(void* p);
extern "C" void func_003444B0(void* a, s32 b, f32 x);
extern "C" void func_00344200(void* a, s32 b, f32 x);
struct O { char p[0x6C8]; void* f6C8; };
extern "C" void func_00513FD0(O* t, s32 v) {
    if (func_0047DAA0(func_0047D8A0()) == 0) {
        func_003444B0(t->f6C8, v, 33.0f);
        func_00344200(t->f6C8, v, -6.5f);
    } else {
        func_003444B0(t->f6C8, v, 22.0f);
        func_00344200(t->f6C8, v, -5.5f);
    }
}
