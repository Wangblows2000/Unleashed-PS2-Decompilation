// Family template: state dispatch through a local table of 7 pointers to member functions,
// `void (C::*tbl[7])() = {...}` copied from compiler-local .rodata, then (this->*tbl[s32 at +@N0@])()
// through __ptmf_scall (same idiom as w10_pmf2_distinct_dispatch). Targets come from each member's .rodata PMF
// constants (table below, read from the original bytes). Class and state names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W18PMF_w18_pmf7_word_dispatch_328
#define DEF_W18PMF_w18_pmf7_word_dispatch_328
#define W18PMF_CAT2(a, b) a##b
#define W18PMF_CAT(a, b) W18PMF_CAT2(a, b)
#define W18PMF_T1_009883D0 func_009880B0
#define W18PMF_T2_009883D0 func_00988100
#define W18PMF_T3_009883D0 func_00988180
#define W18PMF_T4_009883D0 func_009881F0
#define W18PMF_T5_009883D0 func_00988250
#define W18PMF_T6_009883D0 func_009882C0
#define W18PMF_T7_009883D0 func_00988350
#define W18PMF_T1_0098D9C0 func_0098CE80
#define W18PMF_T2_0098D9C0 func_0098CEE0
#define W18PMF_T3_0098D9C0 func_0098D0E0
#define W18PMF_T4_0098D9C0 func_0098D240
#define W18PMF_T5_0098D9C0 func_0098D560
#define W18PMF_T6_0098D9C0 func_0098D600
#define W18PMF_T7_0098D9C0 func_0098D920
#endif
struct W18PmfObj_w18_pmf7_word_dispatch_328 {
    void W18PMF_CAT(W18PMF_T1_, @SELF@)();
    void W18PMF_CAT(W18PMF_T2_, @SELF@)();
    void W18PMF_CAT(W18PMF_T3_, @SELF@)();
    void W18PMF_CAT(W18PMF_T4_, @SELF@)();
    void W18PMF_CAT(W18PMF_T5_, @SELF@)();
    void W18PMF_CAT(W18PMF_T6_, @SELF@)();
    void W18PMF_CAT(W18PMF_T7_, @SELF@)();
};
extern "C" void func_@SELF@(W18PmfObj_w18_pmf7_word_dispatch_328* self) {
    void (W18PmfObj_w18_pmf7_word_dispatch_328::*tbl[7])() = { &W18PmfObj_w18_pmf7_word_dispatch_328::W18PMF_CAT(W18PMF_T1_, @SELF@), &W18PmfObj_w18_pmf7_word_dispatch_328::W18PMF_CAT(W18PMF_T2_, @SELF@), &W18PmfObj_w18_pmf7_word_dispatch_328::W18PMF_CAT(W18PMF_T3_, @SELF@), &W18PmfObj_w18_pmf7_word_dispatch_328::W18PMF_CAT(W18PMF_T4_, @SELF@), &W18PmfObj_w18_pmf7_word_dispatch_328::W18PMF_CAT(W18PMF_T5_, @SELF@), &W18PmfObj_w18_pmf7_word_dispatch_328::W18PMF_CAT(W18PMF_T6_, @SELF@), &W18PmfObj_w18_pmf7_word_dispatch_328::W18PMF_CAT(W18PMF_T7_, @SELF@) };
    (self->*tbl[*(s32*)((u8*)self + @N0@)])();
}
