#include "common.h"
class W { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32 f); };
class Z { public: char pad[0x10]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); };
struct A { char pad[8]; Z* z; };
struct C { char pad[0x24]; s32 n; };
extern f32 D_008709A8;
struct G8 { s32 a; s32 b; };
extern G8 D_00872C0C;
extern "C" void* func_000E77B0();
extern "C" void func_001EC8F0(void* a, f32 f);
extern "C" void* func_001F7740();
extern "C" void func_001F79A0(void* a);
extern "C" void func_000E8A10(A* a);
extern "C" s32 func_000E8AC0(A* a);
extern "C" f32 func_001ECB90(void* a, f32 f);
extern "C" W* func_000E5920();
extern "C" C* func_000E65B0(G8* p);
extern "C" void func_001EC990(void* a, f32 f);
extern "C" void func_001F79B0(void* a);
extern "C" s32 MActionSonic_vfunc03(A* a) {
    func_001EC8F0(func_000E77B0(), D_008709A8);
    func_001F79A0(func_001F7740());
    func_000E8A10(a);
    s32 s0 = func_000E8AC0(a);
    f32 f = func_001ECB90(func_000E77B0(), D_008709A8);
    func_000E5920()->v3(f);
    C* c = func_000E65B0(&D_00872C0C);
    c->n = c->n + 1;
    func_001EC990(func_000E77B0(), D_008709A8);
    func_001F79B0(func_001F7740());
    if (a->z) a->z->v8();
    return s0;
}
/* MActionSonic_vfunc03 was func_000E8920 (address 0x000E8920); evidence: analysis/naming/names.csv */
