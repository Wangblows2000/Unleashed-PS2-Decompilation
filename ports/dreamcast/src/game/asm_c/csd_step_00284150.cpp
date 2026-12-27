/* func_00284150 (project; f12 dt): lets every scene of a CSD project advance by dt (scene slot + 0x20 = 0x287070, csd_scene_step_00287070.cpp),
 * after 0x285370 and 0x284CF0 (project). About 55 scenes an update. In place here: the handle 0x2864C0 and the step 0xFEA60 in the tree of
 * scenes { left, right, parent | colour, priority, scene handle }; its next node is looked for after the scene has run, as in the original.
 * Test: tests/asm_c/test_csdtrack.sh (translation of the original against this, host). */
#include "shared.h"
extern "C" void func_00285370(void), func_00284CF0(u32);
extern "C" void func_00284150(u32 s, f32 dt) {   /* argmask: 1 1 0 - */
    static dc_ic_t ic;
    if (!W(s + 0xC)) return;
    func_00285370();
    func_00284CF0(s);
    for (u32 n = W(s + 0x2C); n != s + 0x24; n = tree_step(n, 4)) {
        const u32 h = W(n + 0x14), c = h ? W(h) : 0;
        ((u32 (*)(u32, f32))mips_ic(&ic, W(W(c) + 0x20)))(c, dt);
    }
}
