// Family template: state dispatch through a local table of 3 pointers to member functions,
// `void (C::*tbl[3])() = {...}` copied from compiler-local .rodata, then (this->*tbl[word at +@N0@])()
// through __ptmf_scall (same idiom as w10_pmf2_distinct_dispatch, word index instead of byte). Targets come from
// each member's .rodata PMF constants (table below, read by tools outside the repo from the original bytes).
// Class and state names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W18PMF_184
#define DEF_W18PMF_184
#define W18PMF_CAT2(a, b) a##b
#define W18PMF_CAT(a, b) W18PMF_CAT2(a, b)
#define W18PMF_T1_00397200 func_003972C0
#define W18PMF_T2_00397200 func_00397340
#define W18PMF_T3_00397200 func_003975A0
#define W18PMF_T1_003C1630 func_003C16F0
#define W18PMF_T2_003C1630 func_003C1770
#define W18PMF_T3_003C1630 func_003C17C0
#define W18PMF_T1_003DA740 func_003DA800
#define W18PMF_T2_003DA740 func_003DA810
#define W18PMF_T3_003DA740 func_003DAE60
#define W18PMF_T1_003F06E0 func_003F07A0
#define W18PMF_T2_003F06E0 func_003F0940
#define W18PMF_T3_003F06E0 func_003F0980
#define W18PMF_T1_004C4B10 func_004C4BD0
#define W18PMF_T2_004C4B10 func_004C4C30
#define W18PMF_T3_004C4B10 func_004C4CC0
#define W18PMF_T1_004DE5C0 func_004DE680
#define W18PMF_T2_004DE5C0 func_004DE690
#define W18PMF_T3_004DE5C0 func_004DE7E0
#define W18PMF_T1_004DF880 func_004DF940
#define W18PMF_T2_004DF880 func_004DFBD0
#define W18PMF_T3_004DF880 func_004DFD50
#define W18PMF_T1_00691B70 func_00691C30
#define W18PMF_T2_00691B70 func_00692220
#define W18PMF_T3_00691B70 func_00692370
#define W18PMF_T1_008D8730 func_008D7EA0
#define W18PMF_T2_008D8730 func_008D8050
#define W18PMF_T3_008D8730 func_008D85B0
#define W18PMF_T1_00988430 func_00987E10
#define W18PMF_T2_00988430 func_00987F90
#define W18PMF_T3_00988430 func_00988180
#define W18PMF_T1_00988CC0 func_00988500
#define W18PMF_T2_00988CC0 func_00988620
#define W18PMF_T3_00988CC0 func_00988750
#define W18PMF_T1_0098B250 func_0098AF20
#define W18PMF_T2_0098B250 func_0098AFB0
#define W18PMF_T3_0098B250 func_0098B1D0
#define W18PMF_T1_0098BE90 func_0098BCD0
#define W18PMF_T2_0098BE90 func_0098BDC0
#define W18PMF_T3_0098BE90 func_0098BE20
#define W18PMF_T1_0098C3B0 func_0098BF50
#define W18PMF_T2_0098C3B0 func_0098BFA0
#define W18PMF_T3_0098C3B0 func_0098C150
#define W18PMF_T1_0098E510 func_0098DC30
#define W18PMF_T2_0098E510 func_0098DC80
#define W18PMF_T3_0098E510 func_0098DE30
#endif
struct W18PmfObj184 {
    void W18PMF_CAT(W18PMF_T1_, @SELF@)();
    void W18PMF_CAT(W18PMF_T2_, @SELF@)();
    void W18PMF_CAT(W18PMF_T3_, @SELF@)();
};
extern "C" void func_@SELF@(W18PmfObj184* self) {
    void (W18PmfObj184::*tbl[3])() = { &W18PmfObj184::W18PMF_CAT(W18PMF_T1_, @SELF@), &W18PmfObj184::W18PMF_CAT(W18PMF_T2_, @SELF@), &W18PmfObj184::W18PMF_CAT(W18PMF_T3_, @SELF@) };
    (self->*tbl[*(s32*)((u8*)self + @N0@)])();
}
