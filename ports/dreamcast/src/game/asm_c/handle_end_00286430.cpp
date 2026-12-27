/* func_00286430 (handle, flag) -- a handle's end: one owner less; flag > 0 (s16): its memory too, through the game's heap. Up to 145 an update.
 * See handle.h. Verification: tests/asm_c/test_handle.sh (translated original against this, host). */
#include "handle.h"
extern "C" u32 func_0028DEE0(void);
extern "C" u32 func_00286430(u32 h, u32 flag) {   /* argmask: 2 0 0 - */
    if (!h) return h;
    U32(h) = 0x851FA0; const u32 n = U32(h + 4); if (n) { unhand(n); U32(h + 4) = 0; }
    if ((int16_t)flag > 0) { const u32 o = func_0028DEE0(); ((fn3)fun(U32(o) + 24))(o, h, 0); }
    return h;
}
