/* w17: ENM_NIGH 0x008D57F0, 192 bytes. Classify a name against two prefixes (lengths 4 and 9) and write a (value, kind) pair when an output is given; always returns 1; roles TENTATIVE. */
#include "common.h"
extern u8 D_00972CF8[];
extern u8 D_00972BF8[];
extern "C" s32 func_00681DD8(const void* a, const void* b, s32 n);
extern "C" s32 func_008D57F0(const char* name, s32* out, s32 val) {
    if (func_00681DD8(name, D_00972CF8, 4) == 0) {
        if (out != 0) {
            out[0] = val;
            out[1] = 2;
        }
        return 1;
    }
    if (func_00681DD8(name, D_00972BF8, 9) == 0) {
        if (out != 0) {
            out[0] = val;
            out[1] = 3;
        }
        return 1;
    }
    if (out != 0) {
        out[0] = val;
        out[1] = 1;
    }
    return 1;
}
