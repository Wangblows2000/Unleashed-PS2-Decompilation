/* func_00113570 (model) -- decomp src/gameplay/t114_func_00113570.cpp: the model's colour draw, with 0x1139B0 (cull), 0x1142C0, 0xD9530, 0xDAB50 and
 * 0x51EDE0 inlined. The result is not used (the original's early exits return whatever its caller left in v0), so the former
 * force_bin.txt row for it is gone.
 * Verification: tests/asm_c/test_other.sh. */
#include "ic.h"
#include "model_draw.h"
extern "C" u32 func_005160C0(u32, u32, f32);
static dc_ic_t ic;
extern "C" u32 func_00113570(u32 s) {   /* argmask: 8 8 0 - */
    if (!W(s + 0x194) || !B(s + 0x28)) return 0;
    if (B(s + 0x2E) == 1 && (s32)W(s + 0x40) >= 0) return 0;
    if (W(s + 0x4C) != 8) {
        const u32 c = W(0x00872CACu), v = ((u32 (*)(u32))mips_ic(&ic, W(W(c) + 0x24)))(c);
        if (func_005160C0(s + 0x160, v, F(W(W(s + 0x68) + 4) + 0xC)) == 0x10) { B(s + 0x28) = 0; return 0; }
    }
    const u32 l = md_begin(), on = md_light_on(s, l);
    if (B(s + 0x2A) == 1) {
        F(s + 0x150) = F(l + 0x14C); F(s + 0x158) = F(l + 0x154);
        F(s + 0x160) = F(s + 0x150); F(s + 0x168) = F(s + 0x158);
    }
    md_state(s);
    const u32 cb = W(0x00873D08u);   /* gp - 0x4268: the material callback (0x522DE0 / 0x522DD0) */
    if (B(ST + 1) == 1) W(0x00873D08u) = 0x001133B0u;
    md_swap(s + 0xF8);
    if ((s32)W(s + 0x40) >= 0) func_00113A20(s, 0x307, 0); else func_00113A20(s, 0x305, 0x60);
    W(0x00873D08u) = cb;
    md_light_off(s, l, on);
    return 0;
}
