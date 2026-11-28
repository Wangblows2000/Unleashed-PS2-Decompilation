#include "common.h"
struct S14Self { char pad[0x170]; void* f170; };
struct S14A { char pad[0x10]; f32 f10; f32 f14; };
extern "C" s32 func_001E47D0(void*);
extern "C" s32 func_00184920(void*);
extern "C" void func_001856D0(void*, s32);
extern "C" void func_001E3020(void*, f32, f32);
extern "C" void func_001CA270(S14Self* self, S14A* a) {
    void* p = self->f170;
    if (func_001E47D0(p) && func_00184920(p)) {
        func_001856D0(p, 0x37);
    } else {
        func_001E3020(p, a->f10, a->f14);
    }
}
