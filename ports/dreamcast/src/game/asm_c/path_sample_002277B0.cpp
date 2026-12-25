/* func_002277B0: point, tangent and normal at a distance (table slot + 0x10); 0: no nodes. See path_walk.h. Test: tests/asm_c/test_pathwalk.sh. */
#include "path_walk.h"
extern "C" u32 func_002277B0(u32 p, u32 point, u32 tangent, u32 normal, f32 t) { return path_sample(p, t, point, tangent, normal); }
