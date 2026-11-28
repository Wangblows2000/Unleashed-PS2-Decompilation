/* w17: ENM_NIGH 0x00922C40, 124 bytes. Returns 0 when a flag word is clear, else combines two float-to-int conversions (a random fraction and a scaled argument) in a boolean helper; roles TENTATIVE. */
#include "common.h"
extern "C" f32 D_00870740;
extern "C" s32 func_00680488();
extern "C" s32 func_00688688(f32 f);
extern "C" s32 func_00539590(s32 a, s32 b);
extern "C" u8 func_00922C40(u8* self, f32 t) {
    if (*(s32*)(self + 0xD9C) == 0) return 0;
    s32 a = func_00688688(4.656613e-10f * (f32)func_00680488());
    s32 b = func_00688688(D_00870740 * t);
    return func_00539590(a, b);
}
