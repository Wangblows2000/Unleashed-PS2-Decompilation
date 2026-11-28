// Family template: o = func_@A0@(); if (!func_@A1@((u8*)o + @N0@, @N1@)) return 0; tmp(D_@A2@); func_@A3@(o, &tmp); ~tmp; return 1;
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W20_STR16
#define DEF_W20_STR16
struct W20Str16 { u32 unk[4]; };
extern "C" void func_000DCC90(W20Str16* self, const char* s);
extern "C" void func_000D2760(W20Str16* self, s32 flags);
#endif
extern const char* D_@A2@;
extern "C" u8* func_@A0@();
extern "C" int func_@A1@(void* p, int v);
extern "C" void func_@A3@(void* o, W20Str16* s);
extern "C" int func_@SELF@() {
    u8* o = func_@A0@();
    if (func_@A1@(o + @N0@, @N1@)) {
        W20Str16 tmp;
        func_000DCC90(&tmp, D_@A2@);
        func_@A3@(o, &tmp);
        func_000D2760(&tmp, -1);
        return 1;
    }
    return 0;
}
