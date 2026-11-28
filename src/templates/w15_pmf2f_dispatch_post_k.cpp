// Family template: (this->*tbl[u8 at +@N0@])(dt) (two PMFs taking a float, from .rodata; table below), then
// func_@A0@(this, dt) and func_@A1@(this, @N1@). Seed 0x00397340. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15PT2F1_TABLE
#define DEF_W15PT2F1_TABLE
#define W15PT2F1_CAT2(a, b) a##b
#define W15PT2F1_CAT(a, b) W15PT2F1_CAT2(a, b)
#define W15PT2F1_T0_00397340 func_00397410
#define W15PT2F1_T1_00397340 func_003974A0
#endif
struct W15PmfT_@SELF@ {
    void W15PT2F1_CAT(W15PT2F1_T0_, @SELF@)(f32 dt);
    void W15PT2F1_CAT(W15PT2F1_T1_, @SELF@)(f32 dt);
};
extern "C" void func_@A0@(W15PmfT_@SELF@* s, f32 dt);
extern "C" void func_@A1@(W15PmfT_@SELF@* s, s32 k);
extern "C" void func_@SELF@(W15PmfT_@SELF@* s, f32 dt) {
    void (W15PmfT_@SELF@::*tbl[2])(f32) = { &W15PmfT_@SELF@::W15PT2F1_CAT(W15PT2F1_T0_, @SELF@), &W15PmfT_@SELF@::W15PT2F1_CAT(W15PT2F1_T1_, @SELF@) };
    (s->*tbl[*((u8*)s + @N0@)])(dt);
    func_@A0@(s, dt);
    func_@A1@(s, @N1@);
}
