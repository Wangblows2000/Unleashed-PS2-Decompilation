#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
typedef CVector_ENM_NIGH V;
struct G8F9480 { u8 p0[0xC]; f32 uC; f32 u10; };
extern "C" u8 D_009764B0[];
extern "C" u8 D_007C2DD0[];
extern "C" u8* func_00164070(void* s);
extern "C" s32 func_002F9570();
extern "C" void func_008F0970(u8* o, void* p);
extern "C" V func_008F0CC0(u8* o);
extern "C" s32 func_008F0C70(u8* o, const V& v, f32 r);
extern "C" V func_008D0250(void* a, const void* b);
extern "C" V func_008D2A00(const V& a, const V& b);
extern "C" void Vec3_Normalize(V* v);
extern "C" void func_001F94D0(V* v, f32 s);
extern "C" G8F9480* func_002EE230();
extern "C" void func_008F2480(u8* o, V* v, s32 n, f32 f);
extern "C" s32 func_008F0C30(u8* o, const V& v);
extern "C" s32 func_008F1C20(u8* o, s32 a, s32 b, s32 c);
extern "C" void func_008F1C70(u8* o);
extern "C" void EnmKillerBee_CStateEvilDie_vfunc05_ENM_NIGH(u8* self) {
    u8* o = func_00164070(self);
    if (!func_002F9570()) {
        func_008F0970(o, D_009764B0);
    } else if (*(s32*)(self + 0x5C) == 0) {
        if (func_008F0C70(o, func_008F0CC0(o), 8.0f)) {
            func_008D0250(o + 0xA90, D_007C2DD0);
            *(s32*)(self + 0x5C) = 1;
        } else {
            V v = func_008D2A00(*(V*)(o + 0x520), func_008F0CC0(o));
            Vec3_Normalize(&v);
            func_001F94D0(&v, 10.0f);
            s32 n = (s32)func_002EE230()->u10;
            func_008F2480(o, &v, n, func_002EE230()->uC);
        }
    } else if (*(s32*)(self + 0x5C) == 1) {
        s32 d = func_008F0C30(o, func_008D2A00(func_008F0CC0(o), *(V*)(o + 0x520)));
        s32 r = func_008F1C20(o, *(s32*)(o + 0xA60), d, (s32)func_002EE230()->u10);
        *(s32*)(o + 0xA60) += r;
        func_008F1C70(o);
    }
}
