#include "common.h"
struct E { f32 x, y, z, w; };
struct M { f32 m[16]; };
extern "C" void func_00521110(M* out, f32 a, f32 b, f32 c);
extern "C" void func_001F8840(E* out, void* a, void* b);
extern "C" void func_001F8A30(M* out, E* a);
extern "C" void func_001FA500(M* out, M* a, M* b);
extern "C" void func_001FA490(void* a, M* b);
extern "C" void func_005188F0(void* a, void* b);
extern "C" f32 D_007C2DC0[];
struct S473180 {
    char pad0[0xC0]; char m0c0[0x20]; char pad1[0x2E0 - 0xE0]; char m2e0[0x10]; char m2f0[0x10]; f32 f300, f304, f308;
    char pad2[0x350 - 0x30C]; f32 f350, f354, f358, f35c;
};
extern "C" void func_00473180(S473180* self) {
    M mc0;
    E eb0, ea0;
    M m60, m20;
    func_00521110(&mc0, self->f300, self->f304, self->f308);
    func_001F8840(&ea0, self->m2f0, &self->f350);
    eb0 = ea0;
    func_001F8A30(&m20, &eb0);
    func_001FA500(&m60, &m20, &mc0);
    func_001FA490(self->m0c0, &m60);
    func_005188F0(self->m0c0, self->m2e0);
    self->f350 = D_007C2DC0[0];
    self->f354 = D_007C2DC0[1];
    self->f358 = D_007C2DC0[2];
    self->f35c = D_007C2DC0[3];
}
