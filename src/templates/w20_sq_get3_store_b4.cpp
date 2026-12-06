// Family template: Squirrel-glue reader: c = func_@A3@(L, D_@A0@); b = (u8)func_@A4@(L, D_@A1@); out->a = func_@A5@(L, D_@A2@);
// out->b(+4) = b; out->c(+8) = c. Names UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 D_@A0@[], D_@A1@[], D_@A2@[];
extern "C" void* func_@A3@(void* L, void* s);
extern "C" u32 func_@A4@(void* L, void* s);
extern "C" u32 func_@A5@(void* L, void* s);
struct W20R3_@SELF@ { u32 a; u8 b; u8 p[3]; void* c; };
extern "C" void func_@SELF@(W20R3_@SELF@* out, void* L) {
    void* c = func_@A3@(L, D_@A0@);
    u8 b = func_@A4@(L, D_@A1@);
    out->a = func_@A5@(L, D_@A2@);
    out->b = b;
    out->c = c;
}
