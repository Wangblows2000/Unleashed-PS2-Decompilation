#include "common.h"
extern "C" {
extern void* D_00872F48;
extern f32 D_00871A54;
extern f32 D_00871A58;
extern u32 D_00871A5C;
extern u32 D_00871A60;
u32 func_001EE370(void*);
f32 func_00332640(void*, u32);
}
extern "C" u32 func_00332250(void* self, s32 mode) {
    u32 n = func_001EE370(D_00872F48);
    u32 sec = 0;
    for (u32 i = 0; i < n; i++) {
        f32 t = func_00332640(self, i);
        sec += (D_00871A58 * D_00871A54 <= t) ? 59 : (u32)t % 60;
    }
    u32 n2 = func_001EE370(D_00872F48);
    u32 ms = 0;
    for (u32 j = 0; j < n2; j++) {
        f32 t = func_00332640(self, j);
        ms += (D_00871A58 * D_00871A54 <= t) ? 999 : (u32)(1000.0f * (t - (f32)(u32)t));
    }
    u32 total = sec + ms / D_00871A5C;
    return mode ? total / D_00871A60 : total % D_00871A60;
}
