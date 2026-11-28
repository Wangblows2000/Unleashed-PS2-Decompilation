// Family template: (this->*tbl[u8 at +@N0@])() (two PMFs from .rodata; table below), then
// func_@A2@(func_@A0@(this, 0), func_@A1@(this)) where func_@A1@ returns a 64-byte matrix by value.
// Seed 0x00416140. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15PT2MX_TABLE
#define DEF_W15PT2MX_TABLE
#define W15PT2MX_CAT2(a, b) a##b
#define W15PT2MX_CAT(a, b) W15PT2MX_CAT2(a, b)
#define W15PT2MX_T0_00416140 func_00416220
#define W15PT2MX_T1_00416140 func_00416390
#define W15PT2MX_T0_0044D1A0 func_0044D280
#define W15PT2MX_T1_0044D1A0 func_0044D3F0
#endif
struct W15PmfT_@SELF@ {
    void W15PT2MX_CAT(W15PT2MX_T0_, @SELF@)();
    void W15PT2MX_CAT(W15PT2MX_T1_, @SELF@)();
};
struct W15M_@SELF@ { f32 m[16]; };
extern "C" void* func_@A0@(W15PmfT_@SELF@* s, s32 i);
extern "C" W15M_@SELF@ func_@A1@(W15PmfT_@SELF@* s);
extern "C" void func_@A2@(void* p, const W15M_@SELF@& m);
extern "C" void func_@SELF@(W15PmfT_@SELF@* s) {
    void (W15PmfT_@SELF@::*tbl[2])() = { &W15PmfT_@SELF@::W15PT2MX_CAT(W15PT2MX_T0_, @SELF@), &W15PmfT_@SELF@::W15PT2MX_CAT(W15PT2MX_T1_, @SELF@) };
    (s->*tbl[*((u8*)s + @N0@)])();
    func_@A2@(func_@A0@(s, 0), func_@A1@(s));
}
