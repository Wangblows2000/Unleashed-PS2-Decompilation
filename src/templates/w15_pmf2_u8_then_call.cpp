// Family template: two-state dispatch (this->*tbl[u8 at +@N0@])() through a local table of two PMFs copied from
// compiler-local .rodata ({0, -1, func}; targets in the table below, read from each member's .rodata), then
// func_@A0@(this). Seed 0x003CFCB0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15PT2C_TABLE
#define DEF_W15PT2C_TABLE
#define W15PT2C_CAT2(a, b) a##b
#define W15PT2C_CAT(a, b) W15PT2C_CAT2(a, b)
#define W15PT2C_T0_003CFCB0 func_003CFD60
#define W15PT2C_T1_003CFCB0 func_003CFDD0
#endif
struct W15PmfT_@SELF@ {
    void W15PT2C_CAT(W15PT2C_T0_, @SELF@)();
    void W15PT2C_CAT(W15PT2C_T1_, @SELF@)();
};
extern "C" void func_@A0@(W15PmfT_@SELF@* s);
extern "C" void func_@SELF@(W15PmfT_@SELF@* s) {
    void (W15PmfT_@SELF@::*tbl[2])() = { &W15PmfT_@SELF@::W15PT2C_CAT(W15PT2C_T0_, @SELF@), &W15PmfT_@SELF@::W15PT2C_CAT(W15PT2C_T1_, @SELF@) };
    (s->*tbl[*((u8*)s + @N0@)])();
    func_@A0@(s);
}
