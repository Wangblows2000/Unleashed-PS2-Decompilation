// Family template: func_@A0@(this, dt), then (this->*tbl[u8 at +@N0@])(dt) through a local table of two
// PMFs taking a float (from .rodata; targets in the table below). Seed 0x00441AF0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15PT2PF_TABLE
#define DEF_W15PT2PF_TABLE
#define W15PT2PF_CAT2(a, b) a##b
#define W15PT2PF_CAT(a, b) W15PT2PF_CAT2(a, b)
#define W15PT2PF_T0_00441AF0 func_00441BB0
#define W15PT2PF_T1_00441AF0 func_00441C80
#endif
struct W15PmfT_@SELF@ {
    void W15PT2PF_CAT(W15PT2PF_T0_, @SELF@)(f32 dt);
    void W15PT2PF_CAT(W15PT2PF_T1_, @SELF@)(f32 dt);
};
extern "C" void func_@A0@(W15PmfT_@SELF@* s, f32 dt);
extern "C" void func_@SELF@(W15PmfT_@SELF@* s, f32 dt) {
    void (W15PmfT_@SELF@::*tbl[2])(f32) = { &W15PmfT_@SELF@::W15PT2PF_CAT(W15PT2PF_T0_, @SELF@), &W15PmfT_@SELF@::W15PT2PF_CAT(W15PT2PF_T1_, @SELF@) };
    func_@A0@(s, dt);
    (s->*tbl[*((u8*)s + @N0@)])(dt);
}
