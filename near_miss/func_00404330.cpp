// near miss: 7/16, null test bnel layout; inner beql vs bne+nop+b
#include "common.h"
extern "C" void* D_00873298;
extern "C" s32 func_002DB3C0(void*, s32);
extern "C" s32 func_00404330(s32, s32* a) {
    if (D_00873298 == 0) return 0;
    switch (func_002DB3C0(D_00873298, *a)) { case 1: return 1; default: return 0; }
}
