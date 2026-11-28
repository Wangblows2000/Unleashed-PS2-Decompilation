#include "common.h"
extern "C" s32 func_00100740(void* a, const void* b);
extern "C" char D_007EBD68[];
extern "C" char D_007EBD70[];
extern "C" void func_0036E880(void* self, void* s, s32* out) {
    if (!func_00100740(s, D_007EBD68)) { *out = 0; }
    else if (!func_00100740(s, D_007EBD70)) { *out = 1; }
    else { *out = 0; }
}
