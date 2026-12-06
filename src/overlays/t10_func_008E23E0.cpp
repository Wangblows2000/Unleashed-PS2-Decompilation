/* t10: ENM_NIGH 0x008E23E0, 324 bytes. Reset step for the player-tracking object returned by func_00164070: set flags, apply a global speed, reset counters, choose a reference frame, compute a heading toward a target and apply the resulting rotation; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001F8A30(void* m, void* src);
struct M { char b[0x40]; M(void* src) { func_001F8A30(this, src); } };
extern "C" void func_001F8AC0(void* q, void* axis, s32 ang);
struct Q { f32 v[4]; Q(void* axis, s32 ang) { func_001F8AC0(this, axis, ang); } };
extern "C" u8 D_007A7090[];
extern "C" u8 D_00880F30[];
extern "C" u8 D_00880F90[];
extern "C" u8* func_00164070();
extern "C" u8* func_002EEAA0();
extern "C" void func_00278A30(u8* o, f32 v);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, const void* b);
extern "C" CVector_ENM_NIGH func_008D0240(const M& m, void* b);
extern "C" void func_00278B40(u8* o, void* a);
extern "C" void func_00278B20(u8* o, void* a);
extern "C" void func_00278B80(u8* o, void* a);
extern "C" CVector_ENM_NIGH func_008DEE50(void* a, void* b);
extern "C" s32 func_008DF940(u8* o, void* a);
extern "C" void func_00278BB0(u8* o, const Q& q);
extern "C" void func_00279180(u8* o);
extern "C" void EnmDarkFloatNormal_CStateDeath_vfunc06_ENM_NIGH() {
    u8* o = func_00164070();
    if (*(s32*)(o + 0xC4) != 0) {
        *(u8*)(o + 0xB90) = 1;
    }
    *(s32*)(o + 0xBFC) = 1;
    func_00278A30(o, *(f32*)(func_002EEAA0() + 0x1C));
    *(f32*)(o + 0xBA8) = *(f32*)(o + 0x9A8);
    *(s32*)(o + 0xBD4) = 0;
    func_008D0250(o + 0xB20, D_007A7090);
    if (*(s32*)(o + 0x9F8) != 0) {
        func_00278B40(o, o + 0xB70);
    } else {
        func_00278B20(o, o + 0x9A4);
    }
    func_00278B80(o, o + 0x9B0);
    func_008DEE50(o + 0xB80, o + 0x9A4);
    func_008D0250(o + 0xAF0, &func_008D0240(M(o + 0x530), D_00880F30));
    s32 a = func_008DF940(o, o + 0xAF0);
    *(s32*)(o + 0xBBC) = a;
    func_00278BB0(o, Q(D_00880F90, a));
    func_00279180(o);
}
