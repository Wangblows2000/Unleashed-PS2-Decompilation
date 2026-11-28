// Family template: tmp(self->w4); func_@A0@(self->w0, a, &tmp, b); ~tmp.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W20_STR16
#define DEF_W20_STR16
struct W20Str16 { u32 unk[4]; };
extern "C" void func_000DCC90(W20Str16* self, const char* s);
extern "C" void func_000D2760(W20Str16* self, s32 flags);
#endif
extern "C" void func_@A0@(void* a, int b, W20Str16* s, int c);
extern "C" void func_@SELF@(u32* self, int a, int b) {
    W20Str16 tmp;
    func_000DCC90(&tmp, (const char*)self[1]);
    func_@A0@((void*)self[0], a, &tmp, b);
    func_000D2760(&tmp, -1);
}
