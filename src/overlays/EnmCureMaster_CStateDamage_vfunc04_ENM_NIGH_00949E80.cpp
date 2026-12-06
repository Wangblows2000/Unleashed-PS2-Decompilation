#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" {
extern f32 D_007A7094[];
u8* func_00164070(void* p);
void func_00921BE0(void* p, s32 a);
CVector_ENM_NIGH func_008D0250(void* d, const CVector_ENM_NIGH& s);
f32 func_001F96E0(void* a, void* b);
s32 func_00278A50(void* p);
void func_0091D790(void* p, s32 a, s32 b, s32 c, s32 d, f32 k);
u8* func_002EF9B0();
void func_00922870(void* p, s32 a, f32 k);
s32 func_00922D30(void* p, s32 a, s32 b, s32 c);
}
inline void Sub(u8* o, f32 d) {
    if (func_00278A50(o)) {
        if (d > 0.0f) func_0091D790(o, 0x30, 0, 1, 0, 1.0f);
        else func_0091D790(o, 0x31, 0, 1, 0, 1.0f);
    } else {
        if (d > 0.0f) func_0091D790(o, 0x10, 0, 1, 0, 1.0f);
        else func_0091D790(o, 0x12, 0, 1, 0, 1.0f);
        *(s32*)(o + 0xA54) = 1;
        *(s32*)(o + 0xD74) = 1;
    }
}
extern "C" void EnmCureMaster_CStateDamage_vfunc04_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    *(s32*)(self + 0x5C) = 0;
    *(s32*)(self + 0x64) = 0;
    *(s32*)(self + 0x68) = 0;
    *(f32*)(self + 0x60) = 10.0f;
    func_00921BE0(o, 0);
    func_008D0250(o + 0xCD0, *(CVector_ENM_NIGH*)(o + 0xD10));
    f32 d = func_001F96E0(o + 0xD10, o + 0xCB0);
    switch (*(s32*)(o + 0xA54)) {
    case 0:
        if (*(s32*)(o + 0xD78) != 0 && func_00278A50(o)) {
            *(s32*)(self + 0x6C) = *(u8*)(o + 0xA64);
        } else {
            *(s32*)(self + 0x6C) = 0;
        }
        func_008D0250(self + 0x70, *(CVector_ENM_NIGH*)(o + 0x520));
        if (*(s32*)(o + 0xD7C) == 0) {
            Sub(o, d);
        } else {
            *(s32*)(o + 0xD74) = 1;
            func_0091D790(o, 0, 0, 1, 0, 1.0f);
            *(s32*)(self + 0x64) = 10;
        }
        break;
    case 1:
        if (d > 0.0f) func_0091D790(o, 0x10, 0, 1, 0, 1.0f);
        else func_0091D790(o, 0x12, 0, 1, 0, 1.0f);
        *(s32*)(o + 0xD74) = 1;
        break;
    case 2:
        func_0091D790(o, 0x2E, 0, 1, 0, 1.0f);
        func_00922870(o, 1, *(f32*)(func_002EF9B0() + 0x20));
        *(s32*)(o + 0xD74) = 1;
        if (*(f32*)(o + 0xCD4) < 7.0f) *(f32*)(self + 0x60) = 15.0f;
        break;
    case 3:
        Sub(o, d);
        break;
    case 4:
    default:
        func_00922870(o, 0, D_007A7094[0]);
        func_0091D790(o, 0, 0, 1, 0, 1.0f);
        *(s32*)(o + 0xD74) = 1;
        break;
    }
    if (*(f32*)(o + 0xD54) > 0.0f) {
        *(f32*)(o + 0xD54) = *(f32*)(o + 0xD54) * 1.5f;
        if (*(f32*)(o + 0xD54) > *(f32*)(func_002EF9B0() + 0x3C)) *(f32*)(o + 0xD54) = *(f32*)(func_002EF9B0() + 0x3C);
    }
    if (!func_00278A50(o)) func_00922D30(o, 0x933AE, 0, -1);
}
