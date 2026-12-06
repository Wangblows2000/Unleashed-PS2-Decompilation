#include "common.h"
extern "C" const u8 D_008721E0 __attribute__((section(".sdata")));
extern "C" char D_007FB988[];
extern "C" char D_007FB8B0[];
extern "C" char D_007FB8B8[];
extern "C" char D_007FB9F0[];
extern "C" char D_007FB998[];
extern "C" s32 func_002173B0(void* p, const char* a);
extern "C" s32 func_00217440(void* p, const char* a, const char* b);
extern "C" s32 func_00454A30(u8* self) {
    if (D_008721E0) {
        if (!func_002173B0(self + 0x124, D_007FB988) &&
            (func_00217440(self + 0x124, D_007FB988, D_007FB8B0) ||
             func_00217440(self + 0x124, D_007FB988, D_007FB8B8) ||
             func_00217440(self + 0x124, D_007FB988, D_007FB9F0))) return 1;
    } else if (func_00217440(self + 0x124, D_007FB988, D_007FB998)) {
        return 1;
    }
    return 0;
}
