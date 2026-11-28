// Family template: state dispatch through a local table of 4 pointers to non-virtual member functions,
// `void (C::*tbl[4])() = {...};` copied from compiler-local .rodata (16-byte aligned PMF constants
// {0, -1, func}, zero-filled first), then (this->*tbl[u8 at +@N0@])() through __ptmf_scall.
// Generalises w10_pmf2_distinct_dispatch to other table sizes. Member targets are read from each member's
// .rodata PMF constants (table below); they verify by name (func_XXXXXXXX__<len><class>Fv). Class and
// state names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15PMF4_u8_TABLE
#define DEF_W15PMF4_u8_TABLE
#define W15PMF_CAT2(a, b) a##b
#define W15PMF_CAT(a, b) W15PMF_CAT2(a, b)
#define W15PMF_T0_003C0C50 func_003C0D30
#define W15PMF_T1_003C0C50 func_003C0E90
#define W15PMF_T2_003C0C50 func_003C1170
#define W15PMF_T3_003C0C50 func_003C12F0
#define W15PMF_T0_0042A450 func_0042A530
#define W15PMF_T1_0042A450 func_0042A580
#define W15PMF_T2_0042A450 func_0042A610
#define W15PMF_T3_0042A450 func_0042A660
#define W15PMF_T0_0045F6E0 func_0045F570
#define W15PMF_T1_0045F6E0 func_0045F5B0
#define W15PMF_T2_0045F6E0 func_0045F620
#define W15PMF_T3_0045F6E0 func_0045F670
#define W15PMF_T0_0045FE50 func_0045FCE0
#define W15PMF_T1_0045FE50 func_0045FD20
#define W15PMF_T2_0045FE50 func_0045FD90
#define W15PMF_T3_0045FE50 func_0045FDE0
#define W15PMF_T0_00460620 func_004604B0
#define W15PMF_T1_00460620 func_004604F0
#define W15PMF_T2_00460620 func_00460560
#define W15PMF_T3_00460620 func_004605B0
#define W15PMF_T0_00460E30 func_00460CA0
#define W15PMF_T1_00460E30 func_00460CE0
#define W15PMF_T2_00460E30 func_00460D50
#define W15PMF_T3_00460E30 func_00460DC0
#define W15PMF_T0_004C2980 func_004C2A60
#define W15PMF_T1_004C2980 func_004C2A70
#define W15PMF_T2_004C2980 func_004C2C60
#define W15PMF_T3_004C2980 func_004C2DE0
#define W15PMF_T0_004C34F0 func_004C35D0
#define W15PMF_T1_004C34F0 func_004C3720
#define W15PMF_T2_004C34F0 func_004C3880
#define W15PMF_T3_004C34F0 func_004C3A30
#endif
struct W15PmfObj {
    void W15PMF_CAT(W15PMF_T0_, @SELF@)();
    void W15PMF_CAT(W15PMF_T1_, @SELF@)();
    void W15PMF_CAT(W15PMF_T2_, @SELF@)();
    void W15PMF_CAT(W15PMF_T3_, @SELF@)();
};
extern "C" void func_@SELF@(W15PmfObj* self) {
    void (W15PmfObj::*tbl[4])() = { &W15PmfObj::W15PMF_CAT(W15PMF_T0_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T1_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T2_, @SELF@), &W15PmfObj::W15PMF_CAT(W15PMF_T3_, @SELF@) };
    (self->*tbl[*(u8*)((u8*)self + @N0@)])();
}
