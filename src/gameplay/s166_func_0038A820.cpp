#include "common.h"
struct O { char p[0x4C]; s32 f4C; };
extern "C" O* D_008733FC;
extern "C" bool func_0038A820(s32 x) {
    if (D_008733FC && D_008733FC->f4C == x) return true;
    return false;
}
