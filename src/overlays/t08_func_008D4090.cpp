#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
struct Q10 { f32 a, b, c, d; };
struct M40 { f32 m[16]; };
extern "C" u8 D_00880F90[];
extern "C" u8 D_00880F30[];
extern "C" CVector_ENM_NIGH func_008D2A00(void*, void*);
extern "C" f32 func_0067B4B8(f32 a, f32 b);
extern "C" s32 func_002F8AF0();
extern "C" Q10 func_001F8AC0(void* g, s32 i);
extern "C" void func_00278BB0(u8* o, const Q10& q);
extern "C" M40 func_001F8A30(void* a);
extern "C" CVector_ENM_NIGH func_008D0240(const M40& a, void* g);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, const CVector_ENM_NIGH& b);
inline s32 Step(u8* o, s32 cur, s32 tgt, s32 step) {
    if (*(s32*)(o + 0x9E8) == 0) {
        if (func_002F8AF0() > 0) step += step;
    }
    s32 d = (u16)(tgt - cur);
    if (d & 0x8000) {
        d -= 0x8000;
        d -= 0x8000;
        if (d < -step) d = -step;
    } else {
        if (d > step) d = step;
    }
    return d;
}
extern "C" void func_008D4090(u8* self, void* tgt, s32 step, f32 scale) {
    CVector_ENM_NIGH v = func_008D2A00(tgt, self + 0x520);
    s32 a = (s32)(10430.3779296875f * func_0067B4B8(-v.z, v.x)) + 0x4000;
    s32 d = Step(self, *(s32*)(self + 0xA3C), a, step);
    *(s32*)(self + 0xA3C) = *(s32*)(self + 0xA3C) + d;
    const Q10& q = func_001F8AC0(D_00880F90, *(s32*)(self + 0xA3C));
    func_00278BB0(self, q);
    const M40& m = func_001F8A30(self + 0x530);
    func_008D0250(self + 0xCE0, func_008D0240(m, D_00880F30));
    *(f32*)(self + 0xCC0) = *(f32*)(self + 0xCE0) * scale;
    *(f32*)(self + 0xCC8) = *(f32*)(self + 0xCE8) * scale;
}
