#include "common.h"
extern "C" void func_001F94C0(void* v);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH();
    virtual ~CVector_ENM_NIGH() {}
};
inline CVector_ENM_NIGH::CVector_ENM_NIGH() { func_001F94C0(this); }
struct O {
    u8 p0[0x520];
    u8 m520[0x9E8 - 0x520];
    s32 i9E8;
    u8 p9EC[0xA38 - 0x9EC];
    s32 iA38;
    u8 pA3C[0xA54 - 0xA3C];
    f32 fA54;
    u8 pA58[0xAA4 - 0xA58];
    s32 iAA4;
    u8 pAA8[0xCE0 - 0xAA8];
    u8 mCE0[0xD00 - 0xCE0];
    u8 mD00[0x10];
};
struct T { u8 p0[4]; f32 f4; f32 f8; s32 iC; };
extern "C" {
CVector_ENM_NIGH func_008D2A00(const void* a, const void* b);
void func_001F93B0(CVector_ENM_NIGH* v);
s32 func_008D2A10(O* o);
s32 func_002F9560();
s32 func_00680488();
void func_008D4910(O* o, s32 a);
void func_008D1D70(O* o, s32 a, s32 b);
void func_008D2A20(O* o);
s32 func_008D4AA0(O* o, f32 k);
CVector_ENM_NIGH func_001F93C0(const void* p);
f32 func_001F96E0(CVector_ENM_NIGH* a, void* b);
s32 func_002F8B40(O* o, CVector_ENM_NIGH* v);
}
extern "C" void CStateIdle_vfunc01_ENM_NIGH(T* self, O* o) {
    f32 k = 1.0f;
    s32 anim = -1;
    CVector_ENM_NIGH d = func_008D2A00(o->mD00, o->m520);
    func_001F93B0(&d);
    switch (o->iA38) {
    case 0:
        k = -0.2f;
        if (func_008D2A10(o)) {
            if (func_002F9560() == 1) {
                anim = 0x13;
            } else if (!(func_00680488() & 0x20)) {
                anim = 0x13;
            } else {
                anim = 0x1F;
                o->iA38 = 1;
            }
        } else if (self->iC) {
            func_008D4910(o, 6);
        }
        break;
    case 1:
        k = -0.9f;
        if (func_008D2A10(o)) {
            if (self->iC) {
                func_008D4910(o, 6);
                return;
            }
            o->iA38 = 0;
            anim = 0x13;
        }
        break;
    }
    if (anim >= 0) {
        func_008D1D70(o, anim, 0);
        func_008D2A20(o);
    }
    f32 dt = o->fA54;
    self->f8 = self->f8 - dt;
    if (self->f8 <= 0.0f) {
        if (func_008D4AA0(o, k)) {
            self->iC = 1;
            self->f8 = 10000;
        } else {
            self->f8 = 0.5f + 0.5f * (4.656613e-10f * (f32)func_00680488());
        }
    }
    self->f4 = self->f4 + dt;
    f32 lim = 0.5f;
    if (o->i9E8 == 1) lim = 0.0f;
    if (self->f4 > lim) {
        CVector_ENM_NIGH n = func_001F93C0(&d);
        f32 th;
        if (o->iA38 == 0) th = 0.8f; else th = 0.1f;
        if (o->i9E8 == 1) th = -1.0f;
        if (func_001F96E0(&n, o->mCE0) > th) {
            CVector_ENM_NIGH z;
            s32 c = func_002F8B40(o, &z);
            o->iAA4 = c;
            if (c < 4) {
                func_008D4910(o, 0xE);
                return;
            }
        }
    }
}
