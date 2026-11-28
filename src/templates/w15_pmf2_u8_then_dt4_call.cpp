// Family template: as w15_pmf2_u8_then_dt_call with 4 * frame time: func_@A1@(this + @N1@, 4.0f * func_@A0@()).
// Seed 0x003FF450. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15PT2DT4_TABLE
#define DEF_W15PT2DT4_TABLE
#define W15PT2DT4_CAT2(a, b) a##b
#define W15PT2DT4_CAT(a, b) W15PT2DT4_CAT2(a, b)
#define W15PT2DT4_T0_003FF450 func_003FF510
#define W15PT2DT4_T1_003FF450 func_003FF5C0
#define W15PT2DT4_T0_003FF680 func_003FF740
#define W15PT2DT4_T1_003FF680 func_003FF7D0
#endif
struct W15PmfT_@SELF@ {
    void W15PT2DT4_CAT(W15PT2DT4_T0_, @SELF@)();
    void W15PT2DT4_CAT(W15PT2DT4_T1_, @SELF@)();
};
extern "C" f32 func_@A0@();
extern "C" void func_@A1@(void* p, f32 dt);
extern "C" void func_@SELF@(W15PmfT_@SELF@* s) {
    void (W15PmfT_@SELF@::*tbl[2])() = { &W15PmfT_@SELF@::W15PT2DT4_CAT(W15PT2DT4_T0_, @SELF@), &W15PmfT_@SELF@::W15PT2DT4_CAT(W15PT2DT4_T1_, @SELF@) };
    (s->*tbl[*((u8*)s + @N0@)])();
    func_@A1@((u8*)s + @N1@, 4.0f * func_@A0@());
}
