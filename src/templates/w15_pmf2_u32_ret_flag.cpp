// Family template: two-state dispatch through a local table of two PMFs copied from compiler-local .rodata
// ({0, -1, func}), (this->*tbl[u32 at +@N0@])(), then returns whether the word at +@N1@ is non-zero.
// Seed PHOENIX 0x0098BF10. Member targets read from each member's .rodata PMF constants (table below); they
// verify by name (func_XXXXXXXX__<len><class>Fv). Class and state names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15PRF_TABLE
#define DEF_W15PRF_TABLE
#define W15PRF_CAT2(a, b) a##b
#define W15PRF_CAT(a, b) W15PRF_CAT2(a, b)
#define W15PRF_T0_0098BF10 func_0098B7B0
#define W15PRF_T1_0098BF10 func_0098BE50
#endif
struct W15PrfObj {
    void W15PRF_CAT(W15PRF_T0_, @SELF@)();
    void W15PRF_CAT(W15PRF_T1_, @SELF@)();
};
extern "C" int func_@SELF@(W15PrfObj* self) {
    void (W15PrfObj::*tbl[2])() = { &W15PrfObj::W15PRF_CAT(W15PRF_T0_, @SELF@), &W15PrfObj::W15PRF_CAT(W15PRF_T1_, @SELF@) };
    (self->*tbl[*(u32*)((u8*)self + @N0@)])();
    return *(u32*)((u8*)self + @N1@) != 0;
}
