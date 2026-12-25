/* func_002875F0 (scene, a1) -- src/asm: draw of a CSD scene. Its lists: csd_lists.h.
 * Verification: tests/asm_c/test_csdlists.sh (translation of the original against this, host). */
#include "csd_lists.h"
extern "C" u32 func_002875F0(u32 s, u32 a1) {   /* argmask: 2 0 0 - */
    if (!W(s + 0xC)) return 0;
    around(s, 0x1C, s + 0x60);
    func_0027F580(func_0027F570());
    const u32 v = W(s + 0x88);
    func_0028C0A0(W(s + 0xC), a1, v ? W(v + 0xC) : 0, W(W(s + 0x8C) + 0xC));
    func_0027F5D0(func_0027F570());
    around(s, 0x20, s + 0x70);
    return 0;
}
