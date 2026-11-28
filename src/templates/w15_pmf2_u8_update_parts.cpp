// Family template: (this->*tbl[u8 at +@N0@])() (two PMFs from .rodata; table below); if the word at +@N1@ is set
// and the byte at +@N2@ is not, func_@A2@(this + @N3@, 2.0f); func_@A1@(this + @N4@, func_@A0@()) (frame time);
// func_@A3@(this + @N5@, this->word@N6@, &m, this + @N7@) into a 64-byte local m; func_@A5@(func_@A4@(this, 0), &m).
// Seed 0x004BFBB0. Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W15PT2UP_TABLE
#define DEF_W15PT2UP_TABLE
#define W15PT2UP_CAT2(a, b) a##b
#define W15PT2UP_CAT(a, b) W15PT2UP_CAT2(a, b)
#define W15PT2UP_T0_004BFBB0 func_004BFCC0
#define W15PT2UP_T1_004BFBB0 func_004C0160
#endif
struct W15PmfT_@SELF@ {
    void W15PT2UP_CAT(W15PT2UP_T0_, @SELF@)();
    void W15PT2UP_CAT(W15PT2UP_T1_, @SELF@)();
};
struct W15M_@SELF@ { f32 m[16]; };
extern "C" f32 func_@A0@();
extern "C" void func_@A1@(void* p, f32 dt);
extern "C" void func_@A2@(void* p, f32 v);
extern "C" void func_@A3@(void* a, s32 b, W15M_@SELF@* m, void* c);
extern "C" void* func_@A4@(W15PmfT_@SELF@* s, s32 i);
extern "C" void func_@A5@(void* p, W15M_@SELF@* m);
extern "C" void func_@SELF@(W15PmfT_@SELF@* s) {
    void (W15PmfT_@SELF@::*tbl[2])() = { &W15PmfT_@SELF@::W15PT2UP_CAT(W15PT2UP_T0_, @SELF@), &W15PmfT_@SELF@::W15PT2UP_CAT(W15PT2UP_T1_, @SELF@) };
    (s->*tbl[*((u8*)s + @N0@)])();
    if (*(s32*)((u8*)s + @N1@) && !*((u8*)s + @N2@)) func_@A2@((u8*)s + @N3@, 2.0f);
    func_@A1@((u8*)s + @N4@, func_@A0@());
    W15M_@SELF@ m;
    func_@A3@((u8*)s + @N5@, *(s32*)((u8*)s + @N6@), &m, (u8*)s + @N7@);
    func_@A5@(func_@A4@(s, 0), &m);
}
