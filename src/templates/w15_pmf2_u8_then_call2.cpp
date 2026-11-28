// Family template: as w15_pmf2_u8_then_call, then func_@A0@(this + @N1@, this + @N2@). Seed 0x003EF060.
// Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15PT2D_TABLE
#define DEF_W15PT2D_TABLE
#define W15PT2D_CAT2(a, b) a##b
#define W15PT2D_CAT(a, b) W15PT2D_CAT2(a, b)
#define W15PT2D_T0_003EF060 func_003EF110
#define W15PT2D_T1_003EF060 func_003EF1A0
#endif
struct W15PmfT_@SELF@ {
    void W15PT2D_CAT(W15PT2D_T0_, @SELF@)();
    void W15PT2D_CAT(W15PT2D_T1_, @SELF@)();
};
extern "C" void func_@A0@(void* a, void* b);
extern "C" void func_@SELF@(W15PmfT_@SELF@* s) {
    void (W15PmfT_@SELF@::*tbl[2])() = { &W15PmfT_@SELF@::W15PT2D_CAT(W15PT2D_T0_, @SELF@), &W15PmfT_@SELF@::W15PT2D_CAT(W15PT2D_T1_, @SELF@) };
    (s->*tbl[*((u8*)s + @N0@)])();
    func_@A0@((u8*)s + @N1@, (u8*)s + @N2@);
}
