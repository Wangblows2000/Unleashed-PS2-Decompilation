/* func_00238770: where the point p lies between a and b, 0..1. See path_walk.h. Test: tests/asm_c/test_pathwalk.sh. */
#include "path_walk.h"
extern "C" f32 func_00238770(u32, u32 a, u32 b, u32 p) { return path_foot(v_get(a), v_get(b), v_get(p)); }
