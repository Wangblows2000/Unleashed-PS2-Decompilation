// Family template: o->tbl[i].d = v where tbl (pointer at +@N0@) is an array of 16-byte entries and d is the word at +0xC.
// SYMBOL: func_@SELF@
#include "common.h"
struct W20E16_@SELF@ { u32 a, b, c, d; };
struct W20T_@SELF@ { u8 pad[@N0@]; W20E16_@SELF@* p; };
extern "C" void func_@SELF@(W20T_@SELF@* o, int i, u32 v) { o->p[i].d = v; }
