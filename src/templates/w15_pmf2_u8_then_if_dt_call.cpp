// Family template: (this->*tbl[u8 at +@N0@])() (two PMFs from .rodata, table below); then unless the byte at
// +@N1@ is set, func_@A1@(this + @N2@, func_@A0@()) (frame time). Seed 0x00402110. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15PT2IF_TABLE
#define DEF_W15PT2IF_TABLE
#define W15PT2IF_CAT2(a, b) a##b
#define W15PT2IF_CAT(a, b) W15PT2IF_CAT2(a, b)
#define W15PT2IF_T0_00402110 func_004021E0
#define W15PT2IF_T1_00402110 func_00402280
#endif
struct W15PmfT_@SELF@ {
    void W15PT2IF_CAT(W15PT2IF_T0_, @SELF@)();
    void W15PT2IF_CAT(W15PT2IF_T1_, @SELF@)();
};
extern "C" f32 func_@A0@();
extern "C" void func_@A1@(void* p, f32 dt);
extern "C" void func_@SELF@(W15PmfT_@SELF@* s) {
    void (W15PmfT_@SELF@::*tbl[2])() = { &W15PmfT_@SELF@::W15PT2IF_CAT(W15PT2IF_T0_, @SELF@), &W15PmfT_@SELF@::W15PT2IF_CAT(W15PT2IF_T1_, @SELF@) };
    (s->*tbl[*((u8*)s + @N0@)])();
    if (!*((u8*)s + @N1@)) func_@A1@((u8*)s + @N2@, func_@A0@());
}
