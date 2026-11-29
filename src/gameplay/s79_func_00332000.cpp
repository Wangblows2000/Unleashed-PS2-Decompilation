#include "common.h"
extern "C" f32 D_00871A58;
extern "C" f32 D_00871A54;
extern "C" u32 func_00332000(f32 x) {
    if (D_00871A58 * D_00871A54 <= x) return 999;
    u32 s = (u32)x;
    return (u32)((x - (f32)s) * 1000.0f);
}
