/* func_00286560 (handle, value) -- as 0x2865A0, and the node lets the value go by its own table (kind 1). See handle.h. Verification: tests/asm_c/test_handle.sh. */
#include "handle.h"
extern "C" void func_00286560(u32 h, u32 v) {   /* argmask: 2 0 0 - */
    rehand(h, v); const u32 n = U32(h + 4); if (n) { U32(n + 12) = 0; U32(n + 16) = 1; }
}
