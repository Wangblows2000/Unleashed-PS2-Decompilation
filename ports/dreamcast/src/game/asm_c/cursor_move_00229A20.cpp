/* func_00229A20: the cursor set to a distance; 0: it has no path. See path_walk.h. Test: tests/asm_c/test_pathwalk.sh. */
#include "path_walk.h"
extern "C" u32 func_00229A20(u32 c, f32 t) { return cursor_move(c, t, false); }
