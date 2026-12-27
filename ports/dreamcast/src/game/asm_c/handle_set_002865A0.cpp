/* func_002865A0 (handle, value) -- the handle takes another value, 0: none. See handle.h. Verification: tests/asm_c/test_handle.sh. */
#include "handle.h"
extern "C" void func_002865A0(u32 h, u32 v) { rehand(h, v); }   /* argmask: 2 0 0 - */
