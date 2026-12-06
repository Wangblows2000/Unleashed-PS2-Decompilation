#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
typedef CVector_ENM_NIGH V;
extern "C" u8 D_00979878[];
extern "C" u8 D_00979888[];
extern "C" u8* func_00164070(void* s);
extern "C" s32 func_002F9570();
extern "C" void func_009122B0(u8* o, void* p);
extern "C" V func_00912800(u8* o);
extern "C" V func_008D2A00(const V& a, const V& b);
extern "C" V func_001F93C0(const V& a);
extern "C" V func_008D0250(void* a, const void* b);
extern "C" f32 func_001F96E0(const V& a, const V& b);
extern "C" s32 func_009130E0(u8* o);
extern "C" s32 func_009127B0(u8* o, const V& v, f32 r);
extern "C" void func_00913110(u8* o, s32 a, s32 b, s32 c, f32 f);
extern "C" void EnmTitan_CStateEvilDie_vfunc05_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    if (!func_002F9570()) {
        func_009122B0(o, D_00979878);
    } else if (*(s32*)(self + 0x5C) == 0) {
        V a(*(V*)(o + 0x1070));
        V b = func_008D2A00(func_00912800(o), *(V*)(o + 0x520));
        func_008D0250(&b, &func_001F93C0(b));
        a.y = 0.0f;
        b.y = 0.0f;
        if (func_001F96E0(a, b) < 0.7f) {
            func_009122B0(o, D_00979888);
            return;
        } else {
            *(s32*)(self + 0x5C) = 1;
            return;
        }
    } else if (*(s32*)(self + 0x5C) == 1) {
        if (func_009130E0(o)) {
            if (func_009127B0(o, func_00912800(o), 5.0f)) {
                *(s32*)(o + 0x1090) = 0;
                *(s32*)(o + 0x1098) = 0;
                func_00913110(o, 8, 1, 0, 0.2f);
            } else {
                func_00913110(o, 9, 0, 1, 0.2f);
            }
        }
    }
}
