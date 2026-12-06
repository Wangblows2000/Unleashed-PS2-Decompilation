/* w17: ENM_NIGH 0x008D80E0, 196 bytes. Clear a field, take a threshold value or a random-scaled table float, then call three owner helpers and clear two byte flags; roles TENTATIVE. */
#include "common.h"
extern "C" f32 D_00870468;
extern "C" u8* func_002ED320();
extern "C" s32 func_00680488();
extern "C" void func_008D1ED0(u8* o, s32 a, s32 b, f32 x, f32 y);
extern "C" void func_00278B20(u8* o, u8* p);
extern "C" void func_008D2EE0(u8* o, s32 a);
extern "C" void CStateSleep_vfunc00_ENM_NIGH(u8* self, u8* o) {
    *(f32*)(self + 4) = 0.0f;
    f32 v = *(f32*)(o + 0x9EC);
    if (v < 0.0f) {
        u8* r = func_002ED320();
        f32 k = 4.656613e-10f * (f32)func_00680488();
        *(f32*)(self + 8) = *(f32*)(r + 0x6C) * k;
    } else {
        *(f32*)(self + 8) = v;
    }
    func_008D1ED0(o, 0x13, 0, 1.0f, D_00870468);
    func_00278B20(o, o + 0x99C);
    func_008D2EE0(o, 0);
    *(u8*)(o + 0xA1E) = 0;
    *(u8*)(o + 0xA0C) = 0;
}
