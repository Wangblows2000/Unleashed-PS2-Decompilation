// Family template: call func_@A0@(this, D_@A1@, gp float D_@A2@, 4.0f, 10.0f), then dispatch through a local
// 3-entry table of pointers to member functions (copied from .rodata) indexed by the word at +@N0@, via
// __ptmf_scall. Targets read from each member's .rodata PMF constants. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W18PMF_236
#define DEF_W18PMF_236
#define W18PMF_CAT2(a, b) a##b
#define W18PMF_CAT(a, b) W18PMF_CAT2(a, b)
#define W18PMF_T1_004D3240 func_004D3C70
#define W18PMF_T2_004D3240 func_004D3710
#define W18PMF_T3_004D3240 func_004D3830
#define W18PMF_T1_0098C720 func_0098BFC0
#define W18PMF_T2_0098C720 func_0098C0C0
#define W18PMF_T3_0098C720 func_0098C150
#define W18PMF_T1_0098CD90 func_0098C810
#define W18PMF_T2_0098CD90 func_0098C910
#define W18PMF_T3_0098CD90 func_0098C970
#endif
struct W18PmfObj_236_@SELF@ {
    void W18PMF_CAT(W18PMF_T1_, @SELF@)();
    void W18PMF_CAT(W18PMF_T2_, @SELF@)();
    void W18PMF_CAT(W18PMF_T3_, @SELF@)();
};
extern f32 D_@A2@;
extern u8 D_@A1@[];
extern "C" void func_@A0@(W18PmfObj_236_@SELF@*, u8*, f32, f32, f32);
extern "C" void func_@SELF@(W18PmfObj_236_@SELF@* self) {
    void (W18PmfObj_236_@SELF@::*tbl[3])() = { &W18PmfObj_236_@SELF@::W18PMF_CAT(W18PMF_T1_, @SELF@), &W18PmfObj_236_@SELF@::W18PMF_CAT(W18PMF_T2_, @SELF@), &W18PmfObj_236_@SELF@::W18PMF_CAT(W18PMF_T3_, @SELF@) };
    func_@A0@(self, D_@A1@, D_@A2@, 4.0f, 10.0f);
    (self->*tbl[*(s32*)((u8*)self + @N0@)])();
}
