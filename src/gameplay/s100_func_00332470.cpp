#include "common.h"
extern "C" f32 D_00871A58;
extern "C" f32 D_00871A54;
extern "C" u32 D_00871A64;
extern "C" void* D_00872F48;
extern "C" u32 func_001EE370(void*);
extern "C" f32 func_00332640(void*, u32);
extern "C" u32 func_00332250(void*, s32);
extern "C" u32 func_00332470(char* self, s32 flag) {
    u32 n = func_001EE370(D_00872F48);
    u32 acc = 0;
    u32 i = 0;
    goto test;
body:
    {
        f32 f = func_00332640(self, i);
        u32 k;
        if (D_00871A58 * D_00871A54 <= f) k = 59;
        else k = (u32)(f / 60.0f) % 60;
        acc += k;
        i++;
    }
test:
    if (i < n) goto body;
    u32 v = acc + func_00332250(self, 1);
    if (flag) return v / D_00871A64;
    return v % D_00871A64;
}
