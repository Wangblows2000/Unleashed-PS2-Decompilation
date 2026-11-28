#include "common.h"
struct S14Obj { char pad0[0x7C]; s32 f7C; char pad1[0x47]; u8 fC7; };
extern "C" void* func_00164070(S14Obj*);
extern "C" s32 func_0016DF70(void*, s32);
extern "C" void func_001B7830(S14Obj* self) {
    void* p = func_00164070(self);
    if (func_0016DF70(p, 0x100)) { self->f7C = 1; self->fC7 = 1; }
    if (func_0016DF70(p, 0x80)) { self->f7C = 0; self->fC7 = 1; }
}
