// Family template: state dispatch through a local table of 18 pointers to non-virtual member functions,
// `void (C::*tbl[18])() = {...};` copied from compiler-local .rodata (16-byte aligned PMF constants
// {0, -1, func}, zero-filled first), then (this->*tbl[u32 at +@N0@])() through __ptmf_scall.
// Generalises w10_pmf2_distinct_dispatch to other table sizes. Member targets are read from each member's
// .rodata PMF constants (table below); they verify by name (func_XXXXXXXX__<len><class>Fv). Class and
// state names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15PMF18_u32_TABLE
#define DEF_W15PMF18_u32_TABLE
#define W15PMF_CAT2(a, b) a##b
#define W15PMF_CAT(a, b) W15PMF_CAT2(a, b)
#define W15PMF_T0_00995860 func_00996730
#define W15PMF_T1_00995860 func_00996A30
#define W15PMF_T2_00995860 func_00996B30
#define W15PMF_T3_00995860 func_00997B40
#define W15PMF_T4_00995860 func_00996D20
#define W15PMF_T5_00995860 func_00997200
#define W15PMF_T6_00995860 func_00997CA0
#define W15PMF_T7_00995860 func_00998000
#define W15PMF_T8_00995860 func_00998320
#define W15PMF_T9_00995860 func_00998930
#define W15PMF_T10_00995860 func_00998380
#define W15PMF_T11_00995860 func_009990F0
#define W15PMF_T12_00995860 func_00999AA0
#define W15PMF_T13_00995860 func_00999DC0
#define W15PMF_T14_00995860 func_0099A150
#define W15PMF_T15_00995860 func_0099A9A0
#define W15PMF_T16_00995860 func_0099AA30
#define W15PMF_T17_00995860 func_0099AB40
#endif
struct W15PmfObj {
    void W15PMF_CAT(W15PMF_T0_, @SELF@)();
    void W15PMF_CAT(W15PMF_T1_, @SELF@)();
    void W15PMF_CAT(W15PMF_T2_, @SELF@)();
    void W15PMF_CAT(W15PMF_T3_, @SELF@)();
    void W15PMF_CAT(W15PMF_T4_, @SELF@)();
    void W15PMF_CAT(W15PMF_T5_, @SELF@)();
    void W15PMF_CAT(W15PMF_T6_, @SELF@)();
    void W15PMF_CAT(W15PMF_T7_, @SELF@)();
    void W15PMF_CAT(W15PMF_T8_, @SELF@)();
    void W15PMF_CAT(W15PMF_T9_, @SELF@)();
    void W15PMF_CAT(W15PMF_T10_, @SELF@)();
    void W15PMF_CAT(W15PMF_T11_, @SELF@)();
    void W15PMF_CAT(W15PMF_T12_, @SELF@)();
    void W15PMF_CAT(W15PMF_T13_, @SELF@)();
    void W15PMF_CAT(W15PMF_T14_, @SELF@)();
    void W15PMF_CAT(W15PMF_T15_, @SELF@)();
    void W15PMF_CAT(W15PMF_T16_, @SELF@)();
    void W15PMF_CAT(W15PMF_T17_, @SELF@)();
};
extern "C" void func_@SELF@(W15PmfObj* self, f32 dt) {
    void (W15PmfObj::*tbl[18])() = { &W15PmfObj::W15PMF_CAT(W15PMF_T0_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T1_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T2_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T3_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T4_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T5_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T6_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T7_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T8_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T9_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T10_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T11_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T12_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T13_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T14_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T15_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T16_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T17_, @SELF@) };
    *(f32*)((u8*)self + @N2@) += dt;
    (self->*tbl[*(u32*)((u8*)self + @N0@)])();
}
