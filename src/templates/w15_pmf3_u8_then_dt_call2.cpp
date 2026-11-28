// Family template: (this->*tbl[u8 at +@N0@])() through a local table of three PMFs (from .rodata; table below),
// then func_@A1@(this + @N1@, func_@A0@()) and func_@A1@(this + @N2@, func_@A0@()) (frame time).
// Seed 0x004C3A30. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15PT3DD_TABLE
#define DEF_W15PT3DD_TABLE
#define W15PT3DD_CAT2(a, b) a##b
#define W15PT3DD_CAT(a, b) W15PT3DD_CAT2(a, b)
#define W15PT3DD_T0_004C3A30 func_004C3B20
#define W15PT3DD_T1_004C3A30 func_004C3B70
#define W15PT3DD_T2_004C3A30 func_004C3BD0
#define W15PT3DD_T0_004C4790 func_004C4880
#define W15PT3DD_T1_004C4790 func_004C48D0
#define W15PT3DD_T2_004C4790 func_004C4B10
#endif
struct W15PmfT_@SELF@ {
    void W15PT3DD_CAT(W15PT3DD_T0_, @SELF@)();
    void W15PT3DD_CAT(W15PT3DD_T1_, @SELF@)();
    void W15PT3DD_CAT(W15PT3DD_T2_, @SELF@)();
};
extern "C" f32 func_@A0@();
extern "C" void func_@A1@(void* p, f32 dt);
extern "C" void func_@SELF@(W15PmfT_@SELF@* s) {
    void (W15PmfT_@SELF@::*tbl[3])() = { &W15PmfT_@SELF@::W15PT3DD_CAT(W15PT3DD_T0_, @SELF@), &W15PmfT_@SELF@::W15PT3DD_CAT(W15PT3DD_T1_, @SELF@), &W15PmfT_@SELF@::W15PT3DD_CAT(W15PT3DD_T2_, @SELF@) };
    (s->*tbl[*((u8*)s + @N0@)])();
    func_@A1@((u8*)s + @N1@, func_@A0@());
    func_@A1@((u8*)s + @N2@, func_@A0@());
}
