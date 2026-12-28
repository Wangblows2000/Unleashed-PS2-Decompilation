/* func_003A3A80 (gauge) -- src/asm: the Werehog's life gauge asked from the player and put into the HUD; its row of marks: pips.h.
 * With func_003A45B0 0.45 ms an update in every night stage (0x4E, 0x48, 0x60: c21c trace). Test: tests/asm_c/test_pips.sh. */
#include "pips.h"
extern "C" void func_003A3A80(u32 s) {   /* argmask: 1 0 0 - */
    static dc_ic_t ic;
    const u32 p = func_001ED790(W(GP_ - 0x5028), 0, 0);
    if (!p) return;
    GAUGE g; g.a[0] = 0; g.table = 0x00856368u;
    ((u32 (*)(u32, u32))mips_ic(&ic, W(W(p + 0x1C) + 0x144)))(p, (u32)(uintptr_t)&g);
    gauge_value(&g, CX + 0xC28, B(GP_ - 0x6364));
    const u32 was = W(CX + 0xB8C);
    W(CX + 0xB8C) = B(GP_ - 0x4B20) ? W(GP_ - 0x4B1C) : g.n;
    if (W(CX + 0xA4C) != 11) pip_row(s, 0, 0x00761570u, 0x007F0438u, 5, W(CX + 0xB8C) + 1, [](u32) { return 0u; });
    F(CX + 0xB94) = g.b[0]; F(CX + 0xB98) = g.b[1];
    gauge_moved(CX, was, W(CX + 0xB8C));
}
