// Family template: o = func_@A0@(); func_@A1@(o, @N0@); tmp(D_@A2@); func_@A3@(o, &tmp); ~tmp; func_@A4@(self).
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W20_STR16
#define DEF_W20_STR16
struct W20Str16 { u32 unk[4]; };
extern "C" void func_000DCC90(W20Str16* self, const char* s);
extern "C" void func_000D2760(W20Str16* self, s32 flags);
#endif
extern const char* D_@A2@;
extern "C" void* func_@A0@();
extern "C" void func_@A1@(void* o, int v);
extern "C" void func_@A3@(void* o, W20Str16* s);
extern "C" void func_@A4@(void* self);
extern "C" void func_@SELF@(void* self) {
    void* o = func_@A0@();
    func_@A1@(o, @N0@);
    W20Str16 tmp;
    func_000DCC90(&tmp, D_@A2@);
    func_@A3@(o, &tmp);
    func_000D2760(&tmp, -1);
    func_@A4@(self);
}
