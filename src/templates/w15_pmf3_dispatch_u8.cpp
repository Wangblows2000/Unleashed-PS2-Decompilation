// Family template: state dispatch through a local table of 3 pointers to non-virtual member functions,
// `void (C::*tbl[3])() = {...};` copied from compiler-local .rodata (16-byte aligned PMF constants
// {0, -1, func}, zero-filled first), then (this->*tbl[u8 at +@N0@])() through __ptmf_scall.
// Generalises w10_pmf2_distinct_dispatch to other table sizes. Member targets are read from each member's
// .rodata PMF constants (table below); they verify by name (func_XXXXXXXX__<len><class>Fv). Class and
// state names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15PMF3_u8_TABLE
#define DEF_W15PMF3_u8_TABLE
#define W15PMF_CAT2(a, b) a##b
#define W15PMF_CAT(a, b) W15PMF_CAT2(a, b)
#define W15PMF_T0_00397200 func_003972C0
#define W15PMF_T1_00397200 func_00397340
#define W15PMF_T2_00397200 func_003975A0
#define W15PMF_T0_003C1630 func_003C16F0
#define W15PMF_T1_003C1630 func_003C1770
#define W15PMF_T2_003C1630 func_003C17C0
#define W15PMF_T0_003DA740 func_003DA800
#define W15PMF_T1_003DA740 func_003DA810
#define W15PMF_T2_003DA740 func_003DAE60
#define W15PMF_T0_003F06E0 func_003F07A0
#define W15PMF_T1_003F06E0 func_003F0940
#define W15PMF_T2_003F06E0 func_003F0980
#define W15PMF_T0_004C4B10 func_004C4BD0
#define W15PMF_T1_004C4B10 func_004C4C30
#define W15PMF_T2_004C4B10 func_004C4CC0
#define W15PMF_T0_004DE5C0 func_004DE680
#define W15PMF_T1_004DE5C0 func_004DE690
#define W15PMF_T2_004DE5C0 func_004DE7E0
#define W15PMF_T0_004DF880 func_004DF940
#define W15PMF_T1_004DF880 func_004DFBD0
#define W15PMF_T2_004DF880 func_004DFD50
#define W15PMF_T0_00691B70 func_00691C30
#define W15PMF_T1_00691B70 func_00692220
#define W15PMF_T2_00691B70 func_00692370
#endif
struct W15PmfObj {
    void W15PMF_CAT(W15PMF_T0_, @SELF@)();
    void W15PMF_CAT(W15PMF_T1_, @SELF@)();
    void W15PMF_CAT(W15PMF_T2_, @SELF@)();
};
extern "C" void func_@SELF@(W15PmfObj* self) {
    void (W15PmfObj::*tbl[3])() = { &W15PmfObj::W15PMF_CAT(W15PMF_T0_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T1_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T2_, @SELF@) };
    (self->*tbl[*(u8*)((u8*)self + @N0@)])();
}
