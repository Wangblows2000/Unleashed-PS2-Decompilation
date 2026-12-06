/* t10: ENM_NIGH 0x008EBAF0, 364 bytes. Enter a move state: pick a direction mode from the tracked object's mode, reset the state record, derive a speed from a manager value; in mode 0 compute a target point (offset rotated by the object's orientation, scaled and added to a base point); then request animation 6; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
struct R16 { char b[16]; };
extern "C" void func_001F8A30(void* m, void* src);
struct M { char b[0x40]; M(R16* src) { func_001F8A30(this, src); } };
extern "C" u8 D_00880F30[];
extern "C" u8* func_00164070();
extern "C" u8* func_002EEC50();
extern "C" double func_00688688(f32 x);
extern "C" double func_00688B18(double a, double b);
extern "C" f32 func_00689188(double x);
extern "C" CVector_ENM_NIGH func_008DEE50(void* a, void* b);
extern "C" void func_00516E40(R16* r, void* q);
extern "C" CVector_ENM_NIGH func_008D0240(const M& m, void* b);
extern "C" CVector_ENM_NIGH func_008D0250(void* a, const void* b);
extern "C" void func_001F94D0(void* v, f32 s);
extern "C" void func_001F92E0(void* v, void* a);
extern "C" void func_008E5C70(u8* o, s32 a, s32 b, s32 c, f32 t);
extern "C" void EnmDarkFloatCannon_CStateWalk_vfunc04_ENM_NIGH(u8* t) {
    u8* o = func_00164070();
    *(s32*)(o + 0xBF4) = 0;
    s32 m = *(s32*)(o + 0x9F0);
    if (m == 0 || m == 2) {
        *(s32*)(t + 0x90) = 0;
    } else if (m == 1 || m == 3) {
        *(s32*)(t + 0x90) = 1;
    }
    *(s32*)(t + 0x5C) = 0;
    *(s32*)(t + 0x60) = 0;
    *(s32*)(t + 0x64) = 0;
    *(f32*)(t + 0x68) = func_00689188(func_00688B18(0.001, func_00688688(*(f32*)(func_002EEC50() + 0x14))));
    *(s32*)(t + 0x6C) = 0;
    *(s32*)(t + 0x9C) = 0;
    *(s32*)(t + 0xA0) = 0;
    *(s32*)(t + 0x94) = 0;
    *(s32*)(t + 0x98) = 0;
    if (*(s32*)(t + 0x90) == 0) {
        R16 r;
        if (*(s32*)(o + 0xB9C) == 1) {
            *(s32*)(t + 0x90) = 100;
        }
        func_008DEE50(t + 0x70, o + 0x9A4);
        func_00516E40(&r, o + 0x9B0);
        func_008D0250(t + 0x80, &func_008D0240(M(&r), D_00880F30));
        func_001F94D0(t + 0x80, *(f32*)(o + 0x9F4));
        func_001F92E0(t + 0x80, t + 0x70);
    }
    func_008E5C70(o, 6, 1, 0, 0.2f);
}
