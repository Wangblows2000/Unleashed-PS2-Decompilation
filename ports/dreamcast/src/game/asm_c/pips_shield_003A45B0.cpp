/* func_003A45B0 (gauge) -- src/asm: the Werehog's second gauge, as func_003A3A80 (pips_life_003A3A80.cpp, pips.h). Marks he does not have yet
 * show number 3 up to the life gauge's count, 0 beyond it. Test: tests/asm_c/test_pips.sh. */
#include "pips.h"
extern "C" void func_003A45B0(u32 s) {   /* argmask: 1 0 0 - */
    static dc_ic_t ic;
    const u32 p = func_001ED790(W(GP_ - 0x5028), 0, 0);
    if (!p) return;
    GAUGE g; g.a[0] = 0; g.table = 0x00856348u;
    ((u32 (*)(u32, u32))mips_ic(&ic, W(W(p + 0x1C) + 0x13C)))(p, (u32)(uintptr_t)&g);
    gauge_value(&g, CX + 0xC38, B(GP_ - 0x6360));
    const u32 was = W(CX + 0xB90), on = B(CX + 0xBA4);
    W(CX + 0xB90) = B(GP_ - 0x4B18) ? W(GP_ - 0x4B14) : g.n;
    if (W(CX + 0xA4C) != 11) {
        const u32 life = W(CX + 0xB8C) + 1;
        pip_row(s, PIP_ROW * PIP_SCENES, 0x00761580u, 0x007F04A0u, 6, W(CX + 0xB90) + 1, [life](u32 i) { return life < i ? 0u : 3u; });
    }
    F(CX + 0xB9C) = g.b[0]; F(CX + 0xBA0) = g.b[1];
    B(CX + 0xBA4) = g.on != 0;
    if (B(CX + 0xBA4) && B(CX + 0xBA4) != on) func_003A4260(CX);
    gauge_moved(CX, was, W(CX + 0xB90));
    func_003A4430(CX);
}
