// Family template: string temporary from literal D_@A0@ (char array); return (u8)func_@A1@(self, &tmp).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W20_STR16
#define DEF_W20_STR16
struct W20Str16 { u32 unk[4]; };
extern "C" void func_000DCC90(W20Str16* self, const char* s);
extern "C" void func_000D2760(W20Str16* self, s32 flags);
#endif
extern char D_@A0@[];
extern "C" u8 func_@A1@(void* self, W20Str16* s);
extern "C" u8 func_@SELF@(void* self) {
    W20Str16 tmp;
    func_000DCC90(&tmp, D_@A0@);
    u8 r = func_@A1@(self, &tmp);
    func_000D2760(&tmp, -1);
    return r;
}
