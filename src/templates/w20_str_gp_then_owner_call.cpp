// Family template: tmp(D_@A0@); func_@A2@(func_@A1@(self), &tmp); ~tmp.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W20_STR16
#define DEF_W20_STR16
struct W20Str16 { u32 unk[4]; };
extern "C" void func_000DCC90(W20Str16* self, const char* s);
extern "C" void func_000D2760(W20Str16* self, s32 flags);
#endif
extern const char* D_@A0@;
extern "C" void* func_@A1@(void* self);
extern "C" void func_@A2@(void* o, W20Str16* s);
extern "C" void func_@SELF@(void* self) {
    W20Str16 tmp;
    func_000DCC90(&tmp, D_@A0@);
    func_@A2@(func_@A1@(self), &tmp);
    func_000D2760(&tmp, -1);
}
