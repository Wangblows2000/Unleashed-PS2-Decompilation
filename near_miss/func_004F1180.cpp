// near miss: 13/32, original loads all six floats before stores (5 FPRs); ours interleaves
#include "common.h"
struct V3_004F1180 {
    f32 x, y, z;
    void set(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
};
struct A3_004F1180 { f32 v[3]; };
struct S_004F1180 {
    char pad0[0x52C];
    void* m52C;
    char pad530[0x7B8 - 0x530];
    V3_004F1180 a;
    V3_004F1180 b;
    void set(f32 a0, f32 a1, f32 a2, f32 b0, f32 b1, f32 b2) { a.set(a0, a1, a2); b.set(b0, b1, b2); }
};
extern "C" const V3_004F1180 D_00768400;
extern "C" const A3_004F1180 D_00768410;
extern "C" void func_002B99D0(void* p, s32 f);
extern "C" void func_004F1180(S_004F1180* s) {
    func_002B99D0(s->m52C, 1);
    A3_004F1180 t = D_00768410;
    s->set(D_00768400.x, D_00768400.y, D_00768400.z, t.v[0], t.v[1], t.v[2]);
}
