// Family template: state dispatch through a local table of 4 pointers to member functions,
// `void (C::*tbl[4])() = {...}` copied from compiler-local .rodata, then (this->*tbl[s32 at +@N0@])()
// through __ptmf_scall (same idiom as w10_pmf2_distinct_dispatch). Targets come from each member's .rodata PMF
// constants (table below, read from the original bytes). Class and state names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W18PMF_w18_pmf4_word_dispatch_220
#define DEF_W18PMF_w18_pmf4_word_dispatch_220
#define W18PMF_CAT2(a, b) a##b
#define W18PMF_CAT(a, b) W18PMF_CAT2(a, b)
#define W18PMF_T1_003C0C50 func_003C0D30
#define W18PMF_T2_003C0C50 func_003C0E90
#define W18PMF_T3_003C0C50 func_003C1170
#define W18PMF_T4_003C0C50 func_003C12F0
#define W18PMF_T1_0042A450 func_0042A530
#define W18PMF_T2_0042A450 func_0042A580
#define W18PMF_T3_0042A450 func_0042A610
#define W18PMF_T4_0042A450 func_0042A660
#define W18PMF_T1_0045F6E0 func_0045F570
#define W18PMF_T2_0045F6E0 func_0045F5B0
#define W18PMF_T3_0045F6E0 func_0045F620
#define W18PMF_T4_0045F6E0 func_0045F670
#define W18PMF_T1_0045FE50 func_0045FCE0
#define W18PMF_T2_0045FE50 func_0045FD20
#define W18PMF_T3_0045FE50 func_0045FD90
#define W18PMF_T4_0045FE50 func_0045FDE0
#define W18PMF_T1_00460620 func_004604B0
#define W18PMF_T2_00460620 func_004604F0
#define W18PMF_T3_00460620 func_00460560
#define W18PMF_T4_00460620 func_004605B0
#define W18PMF_T1_00460E30 func_00460CA0
#define W18PMF_T2_00460E30 func_00460CE0
#define W18PMF_T3_00460E30 func_00460D50
#define W18PMF_T4_00460E30 func_00460DC0
#define W18PMF_T1_004C2980 func_004C2A60
#define W18PMF_T2_004C2980 func_004C2A70
#define W18PMF_T3_004C2980 func_004C2C60
#define W18PMF_T4_004C2980 func_004C2DE0
#define W18PMF_T1_004C34F0 func_004C35D0
#define W18PMF_T2_004C34F0 func_004C3720
#define W18PMF_T3_004C34F0 func_004C3880
#define W18PMF_T4_004C34F0 func_004C3A30
#define W18PMF_T1_0098A470 func_00989CE0
#define W18PMF_T2_0098A470 func_00989D70
#define W18PMF_T3_0098A470 func_0098A040
#define W18PMF_T4_0098A470 func_0098A430
#define W18PMF_T1_0099B960 func_0099BA40
#define W18PMF_T2_0099B960 func_0099BAD0
#define W18PMF_T3_0099B960 func_0099BC70
#define W18PMF_T4_0099B960 func_0099BCE0
#endif
struct W18PmfObj_w18_pmf4_word_dispatch_220 {
    void W18PMF_CAT(W18PMF_T1_, @SELF@)();
    void W18PMF_CAT(W18PMF_T2_, @SELF@)();
    void W18PMF_CAT(W18PMF_T3_, @SELF@)();
    void W18PMF_CAT(W18PMF_T4_, @SELF@)();
};
extern "C" void func_@SELF@(W18PmfObj_w18_pmf4_word_dispatch_220* self) {
    void (W18PmfObj_w18_pmf4_word_dispatch_220::*tbl[4])() = { &W18PmfObj_w18_pmf4_word_dispatch_220::W18PMF_CAT(W18PMF_T1_, @SELF@), &W18PmfObj_w18_pmf4_word_dispatch_220::W18PMF_CAT(W18PMF_T2_, @SELF@), &W18PmfObj_w18_pmf4_word_dispatch_220::W18PMF_CAT(W18PMF_T3_, @SELF@), &W18PmfObj_w18_pmf4_word_dispatch_220::W18PMF_CAT(W18PMF_T4_, @SELF@) };
    (self->*tbl[*(s32*)((u8*)self + @N0@)])();
}
