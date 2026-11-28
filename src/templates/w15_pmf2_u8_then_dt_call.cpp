// Family template: two-state dispatch (this->*tbl[u8 at +@N0@])() (local table of two PMFs from .rodata; targets
// in the table below), then func_@A1@(this + @N1@, func_@A0@()) (frame time). Seed 0x004C3880. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15PT2DT_TABLE
#define DEF_W15PT2DT_TABLE
#define W15PT2DT_CAT2(a, b) a##b
#define W15PT2DT_CAT(a, b) W15PT2DT_CAT2(a, b)
#define W15PT2DT_T0_004C3880 func_004C3940
#define W15PT2DT_T1_004C3880 func_004C39F0
#endif
struct W15PmfT_@SELF@ {
    void W15PT2DT_CAT(W15PT2DT_T0_, @SELF@)();
    void W15PT2DT_CAT(W15PT2DT_T1_, @SELF@)();
};
extern "C" f32 func_@A0@();
extern "C" void func_@A1@(void* p, f32 dt);
extern "C" void func_@SELF@(W15PmfT_@SELF@* s) {
    void (W15PmfT_@SELF@::*tbl[2])() = { &W15PmfT_@SELF@::W15PT2DT_CAT(W15PT2DT_T0_, @SELF@), &W15PmfT_@SELF@::W15PT2DT_CAT(W15PT2DT_T1_, @SELF@) };
    (s->*tbl[*((u8*)s + @N0@)])();
    func_@A1@((u8*)s + @N1@, func_@A0@());
}
