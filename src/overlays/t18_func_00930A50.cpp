#include "common.h"
extern "C" f32 D_00945D60[];
extern "C" f32 func_00930A50(void* self, u32 n) {
    f32 r = 1.0f;
    for (u32 i = 0; i < n; i++) {
        r *= (f32)(1.0 - D_00945D60[i]);
    }
    return 1.0f - r;
}
