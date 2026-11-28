// Family template: state dispatch through a local table of 5 pointers to non-virtual member functions,
// `void (C::*tbl[5])() = {...};` copied from compiler-local .rodata (16-byte aligned PMF constants
// {0, -1, func}, zero-filled first), then (this->*tbl[u8 at +@N0@])() through __ptmf_scall.
// Generalises w10_pmf2_distinct_dispatch to other table sizes. Member targets are read from each member's
// .rodata PMF constants (table below); they verify by name (func_XXXXXXXX__<len><class>Fv). Class and
// state names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15PMF5_u8_TABLE
#define DEF_W15PMF5_u8_TABLE
#define W15PMF_CAT2(a, b) a##b
#define W15PMF_CAT(a, b) W15PMF_CAT2(a, b)
#define W15PMF_T0_004310B0 func_004311B0
#define W15PMF_T1_004310B0 func_004311F0
#define W15PMF_T2_004310B0 func_00431260
#define W15PMF_T3_004310B0 func_004312C0
#define W15PMF_T4_004310B0 func_004312F0
#endif
struct W15PmfObj {
    void W15PMF_CAT(W15PMF_T0_, @SELF@)();
    void W15PMF_CAT(W15PMF_T1_, @SELF@)();
    void W15PMF_CAT(W15PMF_T2_, @SELF@)();
    void W15PMF_CAT(W15PMF_T3_, @SELF@)();
    void W15PMF_CAT(W15PMF_T4_, @SELF@)();
};
extern "C" void func_@SELF@(W15PmfObj* self) {
    void (W15PmfObj::*tbl[5])() = { &W15PmfObj::W15PMF_CAT(W15PMF_T0_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T1_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T2_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T3_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T4_, @SELF@) };
    (self->*tbl[*(u8*)((u8*)self + @N0@)])();
}
