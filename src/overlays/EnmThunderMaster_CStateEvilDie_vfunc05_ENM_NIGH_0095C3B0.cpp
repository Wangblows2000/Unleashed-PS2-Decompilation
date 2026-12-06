#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
typedef CVector_ENM_NIGH V;
struct G94CB50 { u8 p0[0x10]; f32 u10; f32 u14; };
extern "C" u8 D_00980658[];
extern "C" u8 D_007C2DD0[];
extern "C" u8* func_00164070(void* s);
extern "C" s32 func_002F9570();
extern "C" V func_00922820(u8* o);
extern "C" void func_00931600(u8* o, void* p);
extern "C" V func_008D2A00(const V& a, const V& b);
extern "C" G94CB50* func_002EF490();
extern "C" void func_009217F0(u8* o, const V& v, s32 n);
extern "C" V func_008D29C0(void* p);
extern "C" s32 func_00921960(u8* o, const V& v, f32 r);
extern "C" V func_008D0250(void* a, const void* b);
extern "C" void func_00932160(u8* o, s32 a, s32 b, s32 c, s32 d, f32 f);
extern "C" void EnmThunderMaster_CStateEvilDie_vfunc05_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    V t = func_00922820(o);
    if (!func_002F9570()) {
        func_00931600(o, D_00980658);
        return;
    }
    if (*(s32*)(self + 0x5C) == 0) {
        if (func_00921960(o, t, 7.0f)) {
            func_008D0250(o + 0xCD0, D_007C2DD0);
            func_00932160(o, 0x1C, 1, 0, 0, 0.2f);
            *(s32*)(self + 0x5C) = 1;
        }
        func_009217F0(o, func_008D2A00(func_00922820(o), *(V*)(o + 0x520)), (s32)func_002EF490()->u14);
        V w = func_008D29C0(o + 0xCB0);
        *(f32*)(o + 0xCD0) = w.x * func_002EF490()->u10;
        *(f32*)(o + 0xCD8) = w.z * func_002EF490()->u10;
    } else if (*(s32*)(self + 0x5C) == 1) {
        func_009217F0(o, func_008D2A00(t, *(V*)(o + 0x520)), (s32)func_002EF490()->u14);
    }
}
