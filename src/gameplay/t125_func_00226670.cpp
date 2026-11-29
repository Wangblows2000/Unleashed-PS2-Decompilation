#include "common.h"
extern "C" void func_001F94C0(void* d);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 Vec;
struct E { s32 n0; char pad[0xC]; Vec v10; char pad2[0x20]; };
struct Src { E* p; };
struct Cfg { u32 n0; f32 f4; u32 n8; };
struct Rec { char b[0x2C]; };
extern "C" Vec func_001DA790(void* m, const Vec& v);
extern "C" void func_00226180(Rec* r, Vec* a, Vec* b, void* m, s32 c, f32 g, u8 d, s32 e, s32 f);
extern "C" Vec func_000DB420(Vec& d, const Vec& s);
extern "C" void func_002359F0(Src* s, Vec* v, f32 f);
extern "C" void func_00226670(Rec** out, Src* src, u32 i0, u32 i1, Vec* dst, s32 c, void* m, Cfg* cfg, u8 d, s32 e, s32 f) {
    E* b = &src->p[i1];
    f32 r = (f32)i0 / (f32)cfg->n0;
    if (src->p[i0].n0 == 1 && b->n0 == 1) {
        Vec v = func_001DA790(m, b->v10);
        func_00226180(*out, dst, &v, m, c, r, d, e, f);
        *out = *out + 1;
        func_000DB420(*dst, v);
    } else {
        u32 n = cfg->n8;
        for (u32 j = 0; j < n; j++) {
            f32 t = r + cfg->f4 * (f32)(j + 1) / (f32)n;
            Vec w;
            func_002359F0(src, &w, t);
            func_000DB420(w, func_001DA790(m, w));
            func_00226180(*out, dst, &w, m, c, t, d, e, f);
            *out = *out + 1;
            func_000DB420(*dst, w);
        }
    }
}
