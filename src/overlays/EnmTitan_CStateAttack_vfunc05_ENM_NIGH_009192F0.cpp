#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
typedef CVector_ENM_NIGH V;
extern "C" u8 D_00979878[];
extern "C" u8* func_00164070(void* s);
extern "C" f32* func_00164090(void* s);
extern "C" V func_00912800(u8* o);
extern "C" V func_008D2A00(const V& a, const V& b);
extern "C" void func_00912690(u8* o, const V& v);
extern "C" s32 func_009130E0(u8* o);
extern "C" void func_009122B0(u8* o, void* p);
extern "C" void EnmTitan_CStateAttack_vfunc05_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    func_00164090(self);
    V d = func_008D2A00(func_00912800(o), *(V*)(o + 0x520));
    func_00912690(o, d);
    switch (*(s32*)(self + 0x60)) {
    case 0: {
        s32 m = *(s32*)(o + 0x1108);
        if (m == 0) {
            *(s32*)(self + 0x60) = 1;
        } else if (m == 1) {
            *(s32*)(self + 0x60) = 0x6F;
        } else if (m == 3) {
            *(s32*)(o + 0x110C) = 0;
            *(s32*)(self + 0x60) = 2;
        } else if (m == 2) {
            *(s32*)(self + 0x60) = 3;
        }
        break;
    }
    case 1:
        if (func_009130E0(o)) *(s32*)(self + 0x60) = 10;
        break;
    case 0x6F:
        if (func_009130E0(o)) *(s32*)(self + 0x60) = 10;
        break;
    case 2:
        *(s32*)(self + 0x60) = 10;
        break;
    case 3:
        if (func_009130E0(o)) *(s32*)(self + 0x60) = 10;
        break;
    case 10:
        if (func_009130E0(o)) {
            *(s32*)(o + 0x1090) = 0;
            *(s32*)(o + 0x1098) = 0;
            *(s32*)(self + 0x60) = 15;
        }
        break;
    case 15:
        if (func_009130E0(o)) {
            *(s32*)(o + 0x1090) = 0;
            *(s32*)(o + 0x1098) = 0;
            func_009122B0(o, D_00979878);
            return;
        }
        break;
    }
}
