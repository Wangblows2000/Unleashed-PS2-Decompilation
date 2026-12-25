/* func_002276F0: a distance brought into the path (table slot + 0x18). See path_walk.h. Test: tests/asm_c/test_pathwalk.sh. */
#include "path_walk.h"
extern "C" f32 func_002276F0(u32 p, f32 t) { return path_fold(p, t); }
