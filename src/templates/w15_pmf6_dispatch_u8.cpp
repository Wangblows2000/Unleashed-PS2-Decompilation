// Family template: state dispatch through a local table of 6 pointers to non-virtual member functions,
// `void (C::*tbl[6])() = {...};` copied from compiler-local .rodata (16-byte aligned PMF constants
// {0, -1, func}, zero-filled first), then (this->*tbl[u8 at +@N0@])() through __ptmf_scall.
// Generalises w10_pmf2_distinct_dispatch to other table sizes. Member targets are read from each member's
// .rodata PMF constants (table below); they verify by name (func_XXXXXXXX__<len><class>Fv). Class and
// state names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15PMF6_u8_TABLE
#define DEF_W15PMF6_u8_TABLE
#define W15PMF_CAT2(a, b) a##b
#define W15PMF_CAT(a, b) W15PMF_CAT2(a, b)
#define W15PMF_T0_003D41A0 func_003D42D0
#define W15PMF_T1_003D41A0 func_003D4330
#define W15PMF_T2_003D41A0 func_003D4380
#define W15PMF_T3_003D41A0 func_003D4390
#define W15PMF_T4_003D41A0 func_003D43A0
#define W15PMF_T5_003D41A0 func_003D43B0
#define W15PMF_T0_003FFB80 func_003FFCB0
#define W15PMF_T1_003FFB80 func_003FFD10
#define W15PMF_T2_003FFB80 func_003FFD50
#define W15PMF_T3_003FFB80 func_003FFDB0
#define W15PMF_T4_003FFB80 func_003FFDF0
#define W15PMF_T5_003FFB80 func_003FFE60
#endif
struct W15PmfObj {
    void W15PMF_CAT(W15PMF_T0_, @SELF@)();
    void W15PMF_CAT(W15PMF_T1_, @SELF@)();
    void W15PMF_CAT(W15PMF_T2_, @SELF@)();
    void W15PMF_CAT(W15PMF_T3_, @SELF@)();
    void W15PMF_CAT(W15PMF_T4_, @SELF@)();
    void W15PMF_CAT(W15PMF_T5_, @SELF@)();
};
extern "C" void func_@SELF@(W15PmfObj* self) {
    void (W15PmfObj::*tbl[6])() = { &W15PmfObj::W15PMF_CAT(W15PMF_T0_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T1_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T2_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T3_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T4_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T5_, @SELF@) };
    (self->*tbl[*(u8*)((u8*)self + @N0@)])();
}
