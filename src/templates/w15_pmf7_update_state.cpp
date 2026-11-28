// Family template: state dispatch through a local table of 7 pointers to non-virtual member functions,
// `void (C::*tbl[7])() = {...};` copied from compiler-local .rodata (16-byte aligned PMF constants
// {0, -1, func}, zero-filled first), then (this->*tbl[u32 at +@N0@])() through __ptmf_scall.
// Generalises w10_pmf2_distinct_dispatch to other table sizes. Member targets are read from each member's
// .rodata PMF constants (table below); they verify by name (func_XXXXXXXX__<len><class>Fv). Class and
// state names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15PMF7_u32_TABLE
#define DEF_W15PMF7_u32_TABLE
#define W15PMF_CAT2(a, b) a##b
#define W15PMF_CAT(a, b) W15PMF_CAT2(a, b)
#define W15PMF_T0_008D76F0 func_008D78C0
#define W15PMF_T1_008D76F0 func_008D7AC0
#define W15PMF_T2_008D76F0 func_008D89B0
#define W15PMF_T3_008D76F0 func_008D8D90
#define W15PMF_T4_008D76F0 func_008D9500
#define W15PMF_T5_008D76F0 func_008D98F0
#define W15PMF_T6_008D76F0 func_008D9C90
#endif
struct W15PmfObj {
    void W15PMF_CAT(W15PMF_T0_, @SELF@)();
    void W15PMF_CAT(W15PMF_T1_, @SELF@)();
    void W15PMF_CAT(W15PMF_T2_, @SELF@)();
    void W15PMF_CAT(W15PMF_T3_, @SELF@)();
    void W15PMF_CAT(W15PMF_T4_, @SELF@)();
    void W15PMF_CAT(W15PMF_T5_, @SELF@)();
    void W15PMF_CAT(W15PMF_T6_, @SELF@)();
};
extern "C" void func_@SELF@(W15PmfObj* self, f32 dt) {
    void (W15PmfObj::*tbl[7])() = { &W15PmfObj::W15PMF_CAT(W15PMF_T0_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T1_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T2_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T3_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T4_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T5_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T6_, @SELF@) };
    *(f32*)((u8*)self + @N2@) += dt;
    (self->*tbl[*(u32*)((u8*)self + @N0@)])();
}
