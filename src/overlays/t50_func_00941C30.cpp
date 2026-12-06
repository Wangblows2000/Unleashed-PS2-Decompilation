#include "common.h"
extern "C" f32 fabsf(f32);
extern "C" void func_001F9760(void* d, const void* s);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct MR { f32 m[16]; };
struct Q4 { f32 x, y, z, w; Q4() {} Q4(const Q4& o) : x(o.x), y(o.y), z(o.z), w(o.w) {} };
struct S {
    u8 p0[0x520]; CVector_ENM_NIGH v520; Q4 q530;
    u8 p540[0xA04 - 0x540]; f32 fA04;
};
struct G { u8 p0[0xD0]; CVector_ENM_NIGH vD0; };
extern "C" {
extern G* D_00872F48;
extern f32 D_00872A48;
extern f32 D_00872A4C;
MR func_001F8A30(const void*);
CVector_ENM_NIGH func_001F9C80(const MR&);
f32 func_0067B4B8(f32, f32);
f32 func_00518920(s32);
f32 func_005189C0(s32);
Q4 func_001F8AC0(const CVector_ENM_NIGH&, s32);
void func_001F8830(Q4*, const Q4&);
void func_00278B80(S*, Q4*);
}
extern "C" s32 func_00941C30(S* self) {
    CVector_ENM_NIGH p(D_00872F48->vD0);
    CVector_ENM_NIGH q(self->v520);
    CVector_ENM_NIGH d = func_001F9C80(func_001F8A30(&self->q530));
    f32 dx;
    f32 dz;
    f32 a = (f32)(s32)(10430.378f * func_0067B4B8(-d.z, d.x)) * 0.0054931640625f;
    while (a > 360.0f) a -= 360.0f;
    while (a < 0.0f) a += 360.0f;
    dx = p.x - q.x;
    dz = p.z - q.z;
    f32 s = func_00518920((s32)(182.04443f * (a + D_00872A48)));
    f32 c = func_005189C0((s32)(182.04443f * (a + D_00872A48)));
    Q4 r = self->q530;
    f32 cr = dx * c - dz * s;
    f32 rate = self->fA04;
    if (fabsf(cr) > D_00872A4C || dx * s + dz * c < 0.0f) {
    if (cr > 0.0f) {
        func_001F8830(&r, func_001F8AC0(CVector_ENM_NIGH(0.0f, 1.0f, 0.0f), (s32)(182.04443f * rate)));
    } else {
        func_001F8830(&r, func_001F8AC0(CVector_ENM_NIGH(0.0f, 1.0f, 0.0f), (s32)(182.04443f * -rate)));
    }
    func_00278B80(self, &r);
    } else {
        return 1;
    }
    return 0;
}
