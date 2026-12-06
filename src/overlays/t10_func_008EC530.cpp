/* t10: ENM_NIGH 0x008EC530, 152 bytes. Enter a wait state: clear/set two flags of the tracked object, reset the state record and arm a random 3..6 timer, then request animation 2; roles TENTATIVE. */
#include "common.h"
extern "C" u8* func_00164070();
extern "C" s32 func_00680488();
extern "C" void func_008E5C70(u8* o, s32 a, s32 b, s32 c, f32 t);
extern "C" void EnmDarkFloatCannon_CStateChase_vfunc04_ENM_NIGH(u8* t) {
    u8* o = func_00164070();
    *(s32*)(o + 0xBF4) = 0;
    *(s32*)(o + 0xC8C) = 1;
    *(s32*)(t + 0x5C) = 0;
    *(f32*)(t + 0x64) = 3.0f + 3.0f * ((1.0f / 2147483648.0f) * (f32)func_00680488());
    *(s32*)(t + 0x60) = 0;
    *(s32*)(t + 0x68) = 0;
    func_008E5C70(o, 2, 1, 0, 0.2f);
}
