#include "common.h"
extern "C" void* D_00872F48;
extern "C" f32 D_00871A54;
extern "C" f32 D_00871A58;
extern "C" u32 D_00871A5C;
extern "C" u32 func_001EE370(void*);
extern "C" f32 func_00332640(void*, u32);
extern "C" u32 func_003320E0(void* self, s32 flag) {
    u32 n = func_001EE370(D_00872F48);
    u32 sum = 0;
    for (u32 i = 0; i < n; i++) {
        f32 f = func_00332640(self, i);
        u32 v;
        if (D_00871A58 * D_00871A54 <= f) {
            v = 999;
        } else {
            v = (u32)(1000.0f * (f - (f32)(u32)f));
        }
        sum += v;
    }
    if (flag) return sum / D_00871A5C;
    return sum % D_00871A5C;
}
