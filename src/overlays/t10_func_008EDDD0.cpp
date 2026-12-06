/* t10: ENM_NIGH 0x008EDDD0, 396 bytes. Enter a jump state: reset the state record with a 3 s duration, compute launch and landing points from the tracked object's frame, derive the per-frame speed from the distance, compute an apex point lifted by 4 units, and reset the object's collision state; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(f32 a, f32 b, f32 c) { x = a; y = b; z = c; }
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
typedef CVector_ENM_NIGH V;
extern "C" u8* func_00164070();
extern "C" V func_008D29B0(void* a, f32 s);
extern "C" V func_008D0250(void* a, const void* b);
extern "C" V func_008D2A00(void* a, void* b);
extern "C" f32 func_001F93A0(const V& v);
extern "C" V func_008D1D10(const V& a, const V& b);
extern "C" V func_008E2840(const V& v, f32 s);
extern "C" void func_0023B0D0(u8* o, s32 a);
extern "C" void EnmDarkFloatCannon_CStateFindMoveJump_vfunc04_ENM_NIGH(u8* t) {
    u8* o = func_00164070();
    *(s32*)(t + 0x5C) = 0;
    *(f32*)(t + 0x60) = 3.0f;
    func_008D0250(t + 0x80, &func_008D29B0(o + 0xAF0, *(f32*)(o + 0x9F4)));
    *(s32*)(t + 0x64) = 0;
    func_008D0250(o + 0xB70, t + 0x80);
    func_008D0250(t + 0x70, o + 0x520);
    f32 d = func_001F93A0(V(func_008D2A00(t + 0x80, t + 0x70))) / *(f32*)(t + 0x60) / 0.016666668f;
    *(f32*)(t + 0x68) = d;
    func_008D0250(t + 0x90, &func_008D1D10(func_008E2840(func_008D1D10(*(V*)(t + 0x70), *(V*)(t + 0x80)), 2.0f), V(0.0f, 4.0f, 0.0f)));
    func_0023B0D0(o, 0);
}
