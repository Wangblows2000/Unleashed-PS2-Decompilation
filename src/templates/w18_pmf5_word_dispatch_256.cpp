// Family template: state dispatch through a local table of 5 pointers to member functions,
// `void (C::*tbl[5])() = {...}` copied from compiler-local .rodata, then (this->*tbl[s32 at +@N0@])()
// through __ptmf_scall (same idiom as w10_pmf2_distinct_dispatch). Targets come from each member's .rodata PMF
// constants (table below, read from the original bytes). Class and state names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W18PMF_w18_pmf5_word_dispatch_256
#define DEF_W18PMF_w18_pmf5_word_dispatch_256
#define W18PMF_CAT2(a, b) a##b
#define W18PMF_CAT(a, b) W18PMF_CAT2(a, b)
#define W18PMF_T1_004310B0 func_004311B0
#define W18PMF_T2_004310B0 func_004311F0
#define W18PMF_T3_004310B0 func_00431260
#define W18PMF_T4_004310B0 func_004312C0
#define W18PMF_T5_004310B0 func_004312F0
#define W18PMF_T1_00987A10 func_00987240
#define W18PMF_T2_00987A10 func_009872D0
#define W18PMF_T3_00987A10 func_009874F0
#define W18PMF_T4_00987A10 func_009878C0
#define W18PMF_T5_00987A10 func_009879D0
#define W18PMF_T1_0098DB30 func_0098D0E0
#define W18PMF_T2_0098DB30 func_0098D240
#define W18PMF_T3_0098DB30 func_0098D560
#define W18PMF_T4_0098DB30 func_0098D600
#define W18PMF_T5_0098DB30 func_0098D920
#endif
struct W18PmfObj_w18_pmf5_word_dispatch_256 {
    void W18PMF_CAT(W18PMF_T1_, @SELF@)();
    void W18PMF_CAT(W18PMF_T2_, @SELF@)();
    void W18PMF_CAT(W18PMF_T3_, @SELF@)();
    void W18PMF_CAT(W18PMF_T4_, @SELF@)();
    void W18PMF_CAT(W18PMF_T5_, @SELF@)();
};
extern "C" void func_@SELF@(W18PmfObj_w18_pmf5_word_dispatch_256* self) {
    void (W18PmfObj_w18_pmf5_word_dispatch_256::*tbl[5])() = { &W18PmfObj_w18_pmf5_word_dispatch_256::W18PMF_CAT(W18PMF_T1_, @SELF@), &W18PmfObj_w18_pmf5_word_dispatch_256::W18PMF_CAT(W18PMF_T2_, @SELF@), &W18PmfObj_w18_pmf5_word_dispatch_256::W18PMF_CAT(W18PMF_T3_, @SELF@), &W18PmfObj_w18_pmf5_word_dispatch_256::W18PMF_CAT(W18PMF_T4_, @SELF@), &W18PmfObj_w18_pmf5_word_dispatch_256::W18PMF_CAT(W18PMF_T5_, @SELF@) };
    (self->*tbl[*(s32*)((u8*)self + @N0@)])();
}
