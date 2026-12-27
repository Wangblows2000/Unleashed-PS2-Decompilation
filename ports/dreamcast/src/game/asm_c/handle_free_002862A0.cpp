/* func_002862A0 (node) -- one owner less; the last one: the value goes by its kind (0 the game's heap, 1 its own table, 2 stays, 3 a function,
 * 4 a deleter object), then the node. See handle.h. Verification: tests/asm_c/test_handle.sh (translated original against this, host). */
#include "handle.h"
extern "C" { u32 func_0028DF20(u32); u32 func_0027F690(u32, u32, u32); }
extern "C" u32 func_002862A0(u32 n) {   /* argmask: 1 0 0 - */
    const u32 c = U32(n + 8) - 1; U32(n + 8) = c; if (c) return 0;
    const u32 v = U32(n), k = U32(n + 16);
    if (v) switch (k) {
    case 0: func_0028DF20(v); U32(n) = 0; break;
    case 1: ((fn3)fun(U32(n + 4) + 12))(n, v, k); break;
    case 2: break;
    case 3: ((fn3)fun(n + 12))(v, v, k); U32(n + 12) = 0; break;
    case 4: {
        u32 d = U32(n + 12); if (d) ((fn3)fun(U32(d) + 8))(d, v, k);
        d = U32(n + 12); if (d) ((fn3)fun(U32(d) + 12))(d, 1, k);
        U32(n + 12) = 0; break;
    }
    default: func_0027F690(0x7CB6A0, v, k);
    }
    return ((fn3)fun(U32(n + 4) + 8))(n, 1, k);
}
