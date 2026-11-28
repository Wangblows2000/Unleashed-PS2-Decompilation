#include "common.h"
struct S14Obj { char pad0[0x74]; s32 f74; };
extern "C" void* func_00164070(S14Obj*);
extern "C" s32 func_0016DF70(void*, s32);
extern "C" void func_001B9B40(S14Obj* self) {
    void* p = func_00164070(self);
    if (func_0016DF70(p, 0x20)) { self->f74 = 0; }
    if (func_0016DF70(p, 0x40)) { self->f74 = 1; }
}
