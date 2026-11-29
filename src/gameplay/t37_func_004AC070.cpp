#include "common.h"
struct V3 { f32 x, y, z; };
extern "C" const V3 D_00766E00;
extern "C" u8 D_0087F7B0[];
extern "C" void* func_00364F90(void);
extern "C" void func_00365470(void* p, s32 n);
extern "C" void func_0010DA70(void* p);
struct Obj { char pad0[0x598]; V3 v; };
extern "C" void func_004AC070(Obj* self) {
    func_00365470(func_00364F90(), 11);
    func_0010DA70(D_0087F7B0);
    self->v = D_00766E00;
}
