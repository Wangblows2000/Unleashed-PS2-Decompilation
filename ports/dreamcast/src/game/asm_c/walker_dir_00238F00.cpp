/* func_00238F00: a direction through the walker's model matrix, unit length, in place. See path_walk.h. Test: tests/asm_c/test_pathwalk.sh. */
#include "path_walk.h"
extern "C" u32 func_00238F00(u32 w, u32 v) { v_put(v, walker_dir(w, v_get(v))); return 0; }
