// Family template: (this->*tbl[u8 at +@N0@])() (two PMFs from .rodata; table below), then func_@A1@(this + @N1@,
// func_@A0@()) and func_@A1@(this + @N2@, func_@A0@()) (frame time). Seed 0x004C3720. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15PT2DD_TABLE
#define DEF_W15PT2DD_TABLE
#define W15PT2DD_CAT2(a, b) a##b
#define W15PT2DD_CAT(a, b) W15PT2DD_CAT2(a, b)
#define W15PT2DD_T0_004C3720 func_004C37F0
#define W15PT2DD_T1_004C3720 func_004C3840
#endif
struct W15PmfT_@SELF@ {
    void W15PT2DD_CAT(W15PT2DD_T0_, @SELF@)();
    void W15PT2DD_CAT(W15PT2DD_T1_, @SELF@)();
};
extern "C" f32 func_@A0@();
extern "C" void func_@A1@(void* p, f32 dt);
extern "C" void func_@SELF@(W15PmfT_@SELF@* s) {
    void (W15PmfT_@SELF@::*tbl[2])() = { &W15PmfT_@SELF@::W15PT2DD_CAT(W15PT2DD_T0_, @SELF@), &W15PmfT_@SELF@::W15PT2DD_CAT(W15PT2DD_T1_, @SELF@) };
    (s->*tbl[*((u8*)s + @N0@)])();
    func_@A1@((u8*)s + @N1@, func_@A0@());
    func_@A1@((u8*)s + @N2@, func_@A0@());
}
