/* t26: ENM_NIGH 0x008F55F0, 408 bytes. Leap update: advance the progress at +0x64 by 1/duration (clamped to 1, finishing the leap), place the object on the arc through +0x70/+0x80/+0x90, derive its velocity and heading, and switch state when done; roles TENTATIVE. */
#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH* o) { func_001F9760(this, o); }
    virtual ~CVector_ENM_NIGH() {}
};
typedef CVector_ENM_NIGH V;
extern "C" V D_007C2DD0;
extern "C" u8 D_009764B0[];
extern "C" u8* func_00164070();
extern "C" double func_00688688(f32 a);
extern "C" double func_00688D68(double a, double b);
extern "C" f32 func_00689188(double a);
extern "C" V func_002790B0(u8* o, void* a, void* b, void* c, f32 t);
extern "C" V func_008D0250(void* a, const V& b);
extern "C" V func_008D2A00(void* a, const V& b);
extern "C" V func_008E2840(const V& v, f32 s);
extern "C" s32 func_00279020(u8* o, const V& v);
extern "C" s32 func_008F1C20(u8* o, s32 a, s32 b, s32 c);
extern "C" void func_008F1C70(u8* o);
extern "C" void func_008F0970(u8* o, void* p);
extern "C" void EnmKillerBee_CStateFindMoveJump_vfunc05_ENM_NIGH(u8* t) {
    u8* o = func_00164070();
    f32 v = *(f32*)(t + 0x64) + func_00689188(func_00688D68(1.0, func_00688688(*(f32*)(t + 0x68))));
    *(f32*)(t + 0x64) = v;
    if (v > 1.0f) {
        *(f32*)(t + 0x64) = 1.0f;
        *(s32*)(t + 0x5C) = 1;
    }
    func_008D0250(t + 0xA0, func_002790B0(o, t + 0x70, t + 0x80, t + 0x90, *(f32*)(t + 0x64)));
    V p((V*)(o + 0x520));
    V d = func_008D2A00(t + 0xA0, p);
    V e = func_008E2840(d, 1.0f / 60.0f);
    func_008D0250(o + 0xA90, *(s32*)(t + 0x5C) ? D_007C2DD0 : e);
    *(s32*)(o + 0xA60) += func_008F1C20(o, *(s32*)(o + 0xA60), func_00279020(o, d), 0x8000);
    func_008F1C70(o);
    if (*(s32*)(t + 0x5C)) {
        *(s32*)(o + 0xA14) = 0;
        *(s32*)(o + 0xA3C) = 1;
        func_008F0970(o, D_009764B0);
        return;
    }
}
