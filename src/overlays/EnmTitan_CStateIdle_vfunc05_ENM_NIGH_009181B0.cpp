#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o);
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001F9760(CVector_ENM_NIGH* d, const CVector_ENM_NIGH* s);
inline CVector_ENM_NIGH::CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
extern "C" {
extern u8 D_00979880[];
extern u8 D_00979888[];
extern u8 D_00979898[];
extern u8 D_009798A0[];
u8* func_00164070(void* p);
f32* func_00164090(void* p);
CVector_ENM_NIGH func_00912800(void* o);
CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
CVector_ENM_NIGH func_001F93C0(const CVector_ENM_NIGH* a);
f32 func_001F96E0(const CVector_ENM_NIGH* a, const CVector_ENM_NIGH* b);
f32 func_001F93A0(const CVector_ENM_NIGH* a);
s32 func_002F9560();
f32 func_00913940(void* o);
u8* func_002EEFB0();
void func_009122B0(void* o, void* p);
s32 func_009127B0(void* o, void* p, f32 k);
s32 func_009130E0(void* o);
s32 func_009130F0(void* o);
void func_00913110(void* o, s32 a, s32 b, s32 c, f32 k);
s32 func_00680488();
}
extern "C" void EnmTitan_CStateIdle_vfunc05_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    f32 dt = 0.016666668f * *func_00164090(self);
    CVector_ENM_NIGH a(*(CVector_ENM_NIGH*)(o + 0x1070));
    CVector_ENM_NIGH b(*(CVector_ENM_NIGH*)(o + 0x520));
    CVector_ENM_NIGH c = func_00912800(o);
    c.y = 0.0f;
    b.y = 0.0f;
    CVector_ENM_NIGH d = func_008D2A00(c, b);
    a.y = 0.0f;
    d.y = 0.0f;
    s32 st = *(s32*)(self + 0x6C);
    if (st == 1) {
        if (!func_002F9560()) {
            f32 f = func_00913940(o);
            if (f > *(f32*)(func_002EEFB0() + 0x1C)) {
                func_009122B0(o, D_00979880);
                return;
            }
            CVector_ENM_NIGH e = func_001F93C0(&d);
            f = func_001F96E0(&e, &a);
            if (f < 0.7f) {
                func_009122B0(o, D_00979888);
                return;
            }
            *(f32*)(self + 0x5C) += dt;
            if (f > *(f32*)(func_002EEFB0() + 0x5C) && *(f32*)(self + 0x60) < *(f32*)(self + 0x5C)) {
                f = func_001F93A0(&d);
                if (*(f32*)(func_002EEFB0() + 0x28) < f && f < *(f32*)(func_002EEFB0() + 0x24)) {
                    *(s32*)(o + 0x1108) = 2;
                    func_009122B0(o, D_00979898);
                    return;
                }
                if (f < *(f32*)(func_002EEFB0() + 0x28)) {
                    *(s32*)(o + 0x1108) = 0;
                    func_009122B0(o, D_00979898);
                    return;
                }
            }
            if (func_009127B0(o, o + 0x1080, *(f32*)(func_002EEFB0() + 0x24))) {
                func_009122B0(o, D_009798A0);
                return;
            }
        }
    } else if (st == 200) {
        if (func_009130E0(o)) {
            func_00913110(o, 7, 1, 0, 0.2f);
            *(s32*)(self + 0x6C) = 2;
        }
    } else if (st == 2) {
        if (func_009130E0(o)) {
            if (func_009130F0(o)) {
                func_00913110(o, 8, 1, 0, 0.2f);
                *(s32*)(self + 0x6C) = 1;
            } else {
                *(f32*)(self + 0x5C) += dt;
                if (*(f32*)(self + 0x64) < *(f32*)(self + 0x5C)) {
                    func_00913110(o, 0xC, 0, 0, 0.2f);
                    *(s32*)(self + 0x6C) = 3;
                }
            }
        }
    } else if (st == 3) {
        if (func_009130E0(o)) {
            *(f32*)(self + 0x5C) = 0.0f;
            *(f32*)(self + 0x64) = 1.0f + 8.0f * (4.656613e-10f * (f32)func_00680488());
            func_00913110(o, 7, 1, 0, 0.2f);
            *(s32*)(self + 0x6C) = 2;
        }
    }
}
