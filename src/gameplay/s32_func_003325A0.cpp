#include "common.h"
extern void* D_00872F48;
extern "C" u32 func_001EE370(void*);
extern "C" f32 func_00332630(void*, u32);
extern "C" f32 func_00332640(void*, u32);
extern "C" s32 func_003325A0(void* self, u32 idx) {
    if (func_001EE370(D_00872F48) <= idx) return 0;
    f32 v = func_00332630(self, idx);
    if (v <= 0.0f) return 1;
    f32 g = func_00332640(self, idx);
    s32 r = 1;
    if (g >= v) r = 0;
    return r;
}
