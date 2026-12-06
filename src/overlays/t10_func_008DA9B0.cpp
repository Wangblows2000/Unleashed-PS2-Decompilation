/* t10: ENM_NIGH 0x008DA9B0, 188 bytes. Build a vector local from two owner fields, step a counter at +0xA3C, damp the X/Z of a velocity when a flag is set and request state 8 unless the current state is 4; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" CVector_ENM_NIGH func_008D2A00(void* a, void* b);
extern "C" s32 func_008D2A30(u8* o, CVector_ENM_NIGH* v);
extern "C" s32 func_008D2D30(u8* o, s32 a, s32 b, s32 c);
extern "C" void func_008D2DD0(u8* o);
extern "C" s32 func_008D4C40(u8* o);
extern "C" void func_008D4910(u8* o, s32 s);
extern "C" void CStateReactiveArmor_vfunc01_ENM_NIGH(void* out, u8* o) {
    CVector_ENM_NIGH v = func_008D2A00(o + 0xD00, o + 0x520);
    s32 r = func_008D2A30(o, &v);
    *(s32*)(o + 0xA3C) += func_008D2D30(o, *(s32*)(o + 0xA3C), r, 0x800);
    func_008D2DD0(o);
    if (*(u8*)(o + 0xA10)) {
        f32 k = 0.9f;
        *(f32*)(o + 0xCC0) *= k;
        *(f32*)(o + 0xCC8) *= k;
    }
    if (func_008D4C40(o) != 4) {
        func_008D4910(o, 8);
    }
}
