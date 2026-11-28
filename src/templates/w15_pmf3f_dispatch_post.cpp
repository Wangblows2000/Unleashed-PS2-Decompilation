// Family template: (this->*tbl[u8 at +@N0@])(dt) through a local table of three PMFs taking a float (from
// .rodata; table below), then func_@A0@(this, dt). Seed 0x0042B0A0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15PT3F_TABLE
#define DEF_W15PT3F_TABLE
#define W15PT3F_CAT2(a, b) a##b
#define W15PT3F_CAT(a, b) W15PT3F_CAT2(a, b)
#define W15PT3F_T0_0042B0A0 func_0042B190
#define W15PT3F_T1_0042B0A0 func_0042B340
#define W15PT3F_T2_0042B0A0 func_0042B430
#endif
struct W15PmfT_@SELF@ {
    void W15PT3F_CAT(W15PT3F_T0_, @SELF@)(f32 dt);
    void W15PT3F_CAT(W15PT3F_T1_, @SELF@)(f32 dt);
    void W15PT3F_CAT(W15PT3F_T2_, @SELF@)(f32 dt);
};
extern "C" void func_@A0@(W15PmfT_@SELF@* s, f32 dt);
extern "C" void func_@SELF@(W15PmfT_@SELF@* s, f32 dt) {
    void (W15PmfT_@SELF@::*tbl[3])(f32) = { &W15PmfT_@SELF@::W15PT3F_CAT(W15PT3F_T0_, @SELF@), &W15PmfT_@SELF@::W15PT3F_CAT(W15PT3F_T1_, @SELF@), &W15PmfT_@SELF@::W15PT3F_CAT(W15PT3F_T2_, @SELF@) };
    (s->*tbl[*((u8*)s + @N0@)])(dt);
    func_@A0@(s, dt);
}
