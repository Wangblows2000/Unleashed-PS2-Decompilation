// Family template: (this->*tbl[u8 at +@N0@])() through a local table of 5 PMFs (from .rodata; targets in
// the table below), then func_@A1@(this + @N1@, func_@A0@()) (frame time). Generated for the ptmf-table group.
// Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15PG5DT_TABLE
#define DEF_W15PG5DT_TABLE
#define W15PG5DT_CAT2(a, b) a##b
#define W15PG5DT_CAT(a, b) W15PG5DT_CAT2(a, b)
#define W15PG5DT_T0_003C09E0 func_003C0B10
#define W15PG5DT_T1_003C09E0 func_003C0C50
#define W15PG5DT_T2_003C09E0 func_003C1370
#define W15PG5DT_T3_003C09E0 func_003C1480
#define W15PG5DT_T4_003C09E0 func_003C1630
#define W15PG5DT_T0_003FF320 func_003FF450
#define W15PG5DT_T1_003FF320 func_003FF650
#define W15PG5DT_T2_003FF320 func_003FF680
#define W15PG5DT_T3_003FF320 func_003FF810
#define W15PG5DT_T4_003FF320 func_003FFB80
#define W15PG5DT_T0_004857B0 func_004858E0
#define W15PG5DT_T1_004857B0 func_00485930
#define W15PG5DT_T2_004857B0 func_00485D00
#define W15PG5DT_T3_004857B0 func_004860D0
#define W15PG5DT_T4_004857B0 func_00486120
#define W15PG5DT_T0_00998800 func_0098C700
#define W15PG5DT_T1_00998800 func_0098CD70
#define W15PG5DT_T2_00998800 func_0098D9A0
#define W15PG5DT_T3_00998800 func_0098DB10
#define W15PG5DT_T4_00998800 func_0098E4F0
#define W15PG5DT_T0_00998930 func_009966E0
#define W15PG5DT_T1_00998930 func_00996A20
#define W15PG5DT_T2_00998930 func_00996B00
#define W15PG5DT_T3_00998930 func_00997B10
#define W15PG5DT_T4_00998930 func_00996D10
#endif
struct W15PmfT_@SELF@ {
    void W15PG5DT_CAT(W15PG5DT_T0_, @SELF@)();
    void W15PG5DT_CAT(W15PG5DT_T1_, @SELF@)();
    void W15PG5DT_CAT(W15PG5DT_T2_, @SELF@)();
    void W15PG5DT_CAT(W15PG5DT_T3_, @SELF@)();
    void W15PG5DT_CAT(W15PG5DT_T4_, @SELF@)();
};
extern "C" f32 func_@A0@();
extern "C" void func_@A1@(void* p, f32 dt);
extern "C" void func_@SELF@(W15PmfT_@SELF@* s) {
    void (W15PmfT_@SELF@::*tbl[5])() = { &W15PmfT_@SELF@::W15PG5DT_CAT(W15PG5DT_T0_, @SELF@), &W15PmfT_@SELF@::W15PG5DT_CAT(W15PG5DT_T1_, @SELF@), &W15PmfT_@SELF@::W15PG5DT_CAT(W15PG5DT_T2_, @SELF@), &W15PmfT_@SELF@::W15PG5DT_CAT(W15PG5DT_T3_, @SELF@), &W15PmfT_@SELF@::W15PG5DT_CAT(W15PG5DT_T4_, @SELF@) };
    (s->*tbl[*((u8*)s + @N0@)])();
    func_@A1@((u8*)s + @N1@, func_@A0@());
}
