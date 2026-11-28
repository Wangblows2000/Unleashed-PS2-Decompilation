#include "common.h"
extern "C" s32 func_00100740(void* a, const void* b);
extern "C" char D_007EB820[];
extern "C" char D_007EB870[];
extern "C" char D_007EB828[];
extern "C" void func_003692E0(void* self, void* s, s32* out) {
    if (!func_00100740(s, D_007EB820)) { *out = 0; }
    else if (!func_00100740(s, D_007EB870)) { *out = 1; }
    else if (!func_00100740(s, D_007EB828)) { *out = 2; }
    else { *out = 0; }
}
