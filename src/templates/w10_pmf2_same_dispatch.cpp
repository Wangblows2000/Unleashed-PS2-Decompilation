// Family template: state dispatch through a local table of two pointers to member functions
// (identical targets), `void (C::*tbl[2])() = { &C::T1, &C::T2 };` copied from compiler-local .rodata (one 16-byte
// aligned PMF constant per entry), then (this->*tbl[byte at +@N0@])() through MW's __ptmf_scall. The member
// targets live only in .rodata relocations, which match_family does not use for placeholder resolution, so they
// come from the per-function table below (read from each member's .rodata PMF constants; mangled names
// func_XXXXXXXX__9W10PmfObjFv verify by name, mwmatch 9f82b4a). Class and state names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W10PMF_TABLE
#define DEF_W10PMF_TABLE
#define W10PMF_CAT2(a, b) a##b
#define W10PMF_CAT(a, b) W10PMF_CAT2(a, b)
#define W10PMF_T1_00325670 func_00325A80
#define W10PMF_T1_00325710 func_00325B80
#define W10PMF_T1_003F1CC0 func_0000001C
#define W10PMF_T1_008DC620 func_008DCA40
#define W10PMF_T1_008DC6C0 func_008DCB40
#define W10PMF_T1_009355F0 func_00935A20
#define W10PMF_T1_00935690 func_00935BD0
#endif
struct W10PmfObj {
    void W10PMF_CAT(W10PMF_T1_, @SELF@)();
};
extern "C" void func_@SELF@(W10PmfObj* self) {
    void (W10PmfObj::*tbl[2])() = { &W10PmfObj::W10PMF_CAT(W10PMF_T1_, @SELF@), &W10PmfObj::W10PMF_CAT(W10PMF_T1_, @SELF@) };
    (self->*tbl[*((u8*)self + @N0@)])();
}
