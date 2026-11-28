// Family template: (this->*tbl[u8 at +@N0@])() through a local table of three PMFs (from .rodata; table below),
// then func_@A1@(this + @N1@, func_@A0@()) (frame time). Seed 0x0032C110. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15PT3DT_TABLE
#define DEF_W15PT3DT_TABLE
#define W15PT3DT_CAT2(a, b) a##b
#define W15PT3DT_CAT(a, b) W15PT3DT_CAT2(a, b)
#define W15PT3DT_T0_0032C110 func_0032C1F0
#define W15PT3DT_T1_0032C110 func_0032C340
#define W15PT3DT_T2_0032C110 func_0032C4C0
#endif
struct W15PmfT_@SELF@ {
    void W15PT3DT_CAT(W15PT3DT_T0_, @SELF@)();
    void W15PT3DT_CAT(W15PT3DT_T1_, @SELF@)();
    void W15PT3DT_CAT(W15PT3DT_T2_, @SELF@)();
};
extern "C" f32 func_@A0@();
extern "C" void func_@A1@(void* p, f32 dt);
extern "C" void func_@SELF@(W15PmfT_@SELF@* s) {
    void (W15PmfT_@SELF@::*tbl[3])() = { &W15PmfT_@SELF@::W15PT3DT_CAT(W15PT3DT_T0_, @SELF@), &W15PmfT_@SELF@::W15PT3DT_CAT(W15PT3DT_T1_, @SELF@), &W15PmfT_@SELF@::W15PT3DT_CAT(W15PT3DT_T2_, @SELF@) };
    (s->*tbl[*((u8*)s + @N0@)])();
    func_@A1@((u8*)s + @N1@, func_@A0@());
}
