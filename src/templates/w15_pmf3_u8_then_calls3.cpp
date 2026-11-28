// Family template: (this->*tbl[u8 at +@N0@])() through a local table of three PMFs (from .rodata; table below),
// then func_@A0@(this, this + @N1@), func_@A1@(this), func_@A2@(this). Seed 0x004CFB60. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15PT3C_TABLE
#define DEF_W15PT3C_TABLE
#define W15PT3C_CAT2(a, b) a##b
#define W15PT3C_CAT(a, b) W15PT3C_CAT2(a, b)
#define W15PT3C_T0_004CFB60 func_004CFC50
#define W15PT3C_T1_004CFB60 func_004D0440
#define W15PT3C_T2_004CFB60 func_004D06A0
#endif
struct W15PmfT_@SELF@ {
    void W15PT3C_CAT(W15PT3C_T0_, @SELF@)();
    void W15PT3C_CAT(W15PT3C_T1_, @SELF@)();
    void W15PT3C_CAT(W15PT3C_T2_, @SELF@)();
};
extern "C" void func_@A0@(W15PmfT_@SELF@* s, void* p);
extern "C" void func_@A1@(W15PmfT_@SELF@* s);
extern "C" void func_@A2@(W15PmfT_@SELF@* s);
extern "C" void func_@SELF@(W15PmfT_@SELF@* s) {
    void (W15PmfT_@SELF@::*tbl[3])() = { &W15PmfT_@SELF@::W15PT3C_CAT(W15PT3C_T0_, @SELF@), &W15PmfT_@SELF@::W15PT3C_CAT(W15PT3C_T1_, @SELF@), &W15PmfT_@SELF@::W15PT3C_CAT(W15PT3C_T2_, @SELF@) };
    (s->*tbl[*((u8*)s + @N0@)])();
    func_@A0@(s, (u8*)s + @N1@);
    func_@A1@(s);
    func_@A2@(s);
}
