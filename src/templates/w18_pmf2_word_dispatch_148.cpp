// Family template: state dispatch through a local table of 2 pointers to member functions,
// `void (C::*tbl[2])() = {...}` copied from compiler-local .rodata, then (this->*tbl[s32 at +@N0@])()
// through __ptmf_scall (same idiom as w10_pmf2_distinct_dispatch). Targets come from each member's .rodata PMF
// constants (table below, read from the original bytes). Class and state names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W18PMF_w18_pmf2_word_dispatch_148
#define DEF_W18PMF_w18_pmf2_word_dispatch_148
#define W18PMF_CAT2(a, b) a##b
#define W18PMF_CAT(a, b) W18PMF_CAT2(a, b)
#define W18PMF_T1_00988630 func_00988520
#define W18PMF_T2_00988630 func_00988570
#define W18PMF_T1_0098AFC0 func_0098AB70
#define W18PMF_T2_0098AFC0 func_0098AD50
#define W18PMF_T1_0098B600 func_0098B150
#define W18PMF_T2_0098B600 func_0098B360
#endif
struct W18PmfObj_w18_pmf2_word_dispatch_148 {
    void W18PMF_CAT(W18PMF_T1_, @SELF@)();
    void W18PMF_CAT(W18PMF_T2_, @SELF@)();
};
extern "C" void func_@SELF@(W18PmfObj_w18_pmf2_word_dispatch_148* self) {
    void (W18PmfObj_w18_pmf2_word_dispatch_148::*tbl[2])() = { &W18PmfObj_w18_pmf2_word_dispatch_148::W18PMF_CAT(W18PMF_T1_, @SELF@), &W18PmfObj_w18_pmf2_word_dispatch_148::W18PMF_CAT(W18PMF_T2_, @SELF@) };
    (self->*tbl[*(s32*)((u8*)self + @N0@)])();
}
