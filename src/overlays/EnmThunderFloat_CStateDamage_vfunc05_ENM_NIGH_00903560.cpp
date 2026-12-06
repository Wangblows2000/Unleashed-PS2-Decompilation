#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" {
extern void* D_00977658[];
extern void* D_00977608[];
u8* func_00164070(void* p);
f32* func_00164090(void* p);
CVector_ENM_NIGH func_008D2A00(void* a, void* b);
f32 func_001F93B0(CVector_ENM_NIGH* v);
void Vec3_Normalize(CVector_ENM_NIGH* v);
s32 func_008DFF30(void* o);
s32 func_00278A50(void* o);
void func_008FBF00(void* o, s32 a, s32 b, s32 c, f32 k);
void func_008FBD00(void* o, void* p);
}
extern "C" void EnmThunderFloat_CStateDamage_vfunc05_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    *(f32*)(o + 0xB10) = *(f32*)(o + 0xB10) * 0.9f;
    *(f32*)(o + 0xB18) = *(f32*)(o + 0xB18) * 0.9f;
    if (*(s32*)(o + 0xBD8)) {
        if (*(s32*)(self + 0x64)) {
            *(f32*)(self + 0x5C) = *(f32*)(self + 0x5C) + 0.016666668f * *func_00164090(self);
            CVector_ENM_NIGH d = func_008D2A00(o + 0x520, self + 0x70);
            d.y = 0.0f;
            f32 r = *(f32*)(o + 0xA78);
            if (*(f32*)(self + 0x5C) > 1.0f || func_001F93B0(&d) >= r * r) *(s32*)(self + 0x64) = 0;
        }
        if (*(s32*)(self + 0x64)) {
            CVector_ENM_NIGH v(*(CVector_ENM_NIGH*)(o + 0xB10));
            v.y = 0.0f;
            Vec3_Normalize(&v);
            *(f32*)(o + 0xB10) = v.x * *(f32*)(o + 0xA7C);
            *(f32*)(o + 0xB18) = v.z * *(f32*)(o + 0xA7C);
        }
    }
    if (func_008DFF30(o)) {
        s32 st = *(s32*)(self + 0x60);
        if (st == 0) {
            if (func_00278A50(o)) {
                if (*(s32*)(self + 0x64) == 0) {
                    *(s32*)(o + 0xBD4) = 0;
                    *(s32*)(o + 0xBB0) = 0;
                    func_008FBF00(o, 2, 1, 0, 0.2f);
                    *(s32*)(self + 0x5C) = 0;
                    *(s32*)(self + 0x60) = 1;
                }
            } else {
                func_008FBD00(o, D_00977658[0]);
            }
        } else if (st == 1) {
            *(f32*)(self + 0x5C) = *(f32*)(self + 0x5C) + 0.016666668f * *func_00164090(self);
            if (*(f32*)(self + 0x5C) > 0.25f) {
                s32 m = *(s32*)(o + 0x9EC);
                if (m == 1 || m == 2) {
                    func_008FBD00(o, D_00977608[0]);
                } else {
                    func_008FBD00(o, *(void**)(o + 0xA4C));
                }
            }
        }
    }
}
