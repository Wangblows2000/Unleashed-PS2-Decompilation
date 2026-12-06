#include "common.h"
struct M { char b[0x40]; M(const M&); } __attribute__((aligned(16)));
struct A { char pad[0xC]; f32 fC; char pad10[0x20]; s32 w30; };
struct B { u32 w0; f32 f4; f32 f8; };
extern "C" {
extern s32 D_00873C18;
s32 func_005169E0(A* a, void* c);
s32 func_00518EE0(f32* out, u32 w, f32 x, f32 y, f32 t);
M func_005182E0(void* c);
s32 func_005190D0(M* d, s32 z, void* c, s32 w, s32 z2, B* b, s32 prev, f32 v);
f32 func_00516C70(M* d);
s32 func_005160C0(A* a, M* d, f32 s);
}
extern "C" s32 func_00516B50(A* a, f32 t, B* b, void* c) {
    if (!b) return func_005169E0(a, c);
    if (b->w0 & 1) {
        D_00873C18 = 0;
        f32 v;
        if (func_00518EE0(&v, b->w0, b->f4, b->f8, t)) {
            f32 vv = v;
            M m = func_005182E0(c);
            M* pm = &m;
            D_00873C18 = func_005190D0(pm, 0, c, a->w30, 0, b, D_00873C18, vv);
            s32 r;
            f32 k = a->fC;
            if (0.0f == k) r = 0;
            else r = func_005160C0(a, pm, k * func_00516C70(pm));
            if (r & 0x10) r |= 1;
            return r & 3;
        }
        return func_005169E0(a, c);
    }
    return -1;
}
