/* t26: ENM_NIGH 0x008E0D00, 428 bytes. Enter a throw/launch state: reset the state record, take the duration from the manager (ms to s), then for mode 0 or 2 place the projectile relative to the owner, set its velocity and request animation 6; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
typedef CVector_ENM_NIGH V;
struct Q16 { f32 a, b, c, d; };
struct M64 { f32 m[16]; };
extern "C" u8 D_00880F30[];
extern "C" u8* func_00164070();
extern "C" u8* func_002EEAA0();
extern "C" double func_00688688(f32 a);
extern "C" double func_00688B18(double a, double b);
extern "C" f32 func_00689188(double a);
extern "C" V func_008DEE50(void* a, void* b);
extern "C" Q16 func_00516E40(void* a);
extern "C" M64 func_001F8A30(const Q16& q);
extern "C" V func_008D0240(const M64& m, void* g);
extern "C" V func_008D0250(void* a, const V& b);
extern "C" void func_001F94D0(void* v, f32 s);
extern "C" void func_001F92E0(void* d, void* s);
extern "C" void func_00905D20(u8* o, s32 a, s32 b, s32 c);
extern "C" void EnmDarkFloatNormal_CStateWalk_vfunc04_ENM_NIGH(u8* t) {
    u8* o = func_00164070();
    *(s32*)(t + 0x90) = *(s32*)(o + 0x9F0);
    *(s32*)(t + 0x5C) = 0;
    *(s32*)(t + 0x60) = 0;
    *(s32*)(t + 0x64) = 0;
    *(f32*)(t + 0x68) = func_00689188(func_00688B18(0.001, func_00688688(*(f32*)(func_002EEAA0() + 0xC))));
    *(s32*)(t + 0x6C) = 0;
    *(s32*)(t + 0x94) = 0;
    *(s32*)(t + 0x98) = 0;
    s32 st = *(s32*)(t + 0x90);
    if (st == 0) {
        if (*(s32*)(o + 0xB9C) == 1) *(s32*)(t + 0x90) = 0x64;
        func_008DEE50(t + 0x70, o + 0x9A4);
        const Q16& q = func_00516E40(o + 0x9B0);
        func_008D0250(t + 0x80, func_008D0240(func_001F8A30(q), D_00880F30));
        func_001F94D0(t + 0x80, *(f32*)(o + 0x9F4));
        func_001F92E0(t + 0x80, t + 0x70);
    } else if (st == 2) {
        if (*(s32*)(o + 0xB9C) == 1) *(s32*)(t + 0x90) = 3;
        func_008DEE50(t + 0x70, o + 0x9A4);
        func_008D0250(t + 0x80, *(V*)(t + 0x70));
        *(f32*)(t + 0x84) += *(f32*)(o + 0x9F4);
        *(f32*)(o + 0xBA8) += *(f32*)(o + 0x9F4);
    }
    func_00905D20(o, 6, 1, 0);
}
