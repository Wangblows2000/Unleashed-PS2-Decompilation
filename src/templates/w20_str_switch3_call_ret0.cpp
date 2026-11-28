// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W20_STR16
#define DEF_W20_STR16
struct W20Str16 { u32 unk[4]; };
extern "C" void func_000DCC90(W20Str16* self, const char* s);
extern "C" void func_000D2760(W20Str16* self, s32 flags);
#endif
// tmp(lit); switch (mode) { 0: set(tmp,0x31); 1: set(tmp,0x32); 2: set(tmp,0x33); } use(self,&tmp); ~tmp; return 0.
extern const char D_@A0@[];
extern "C" void func_@A1@(W20Str16*, int);
extern "C" void func_@A2@(void*, W20Str16*);
extern "C" int func_@SELF@(void* self, void* unused, int mode) {
    W20Str16 tmp;
    func_000DCC90(&tmp, D_@A0@);
    switch (mode) {
    case 0: func_@A1@(&tmp, 0x31); break;
    case 1: func_@A1@(&tmp, 0x32); break;
    case 2: func_@A1@(&tmp, 0x33); break;
    }
    func_@A2@(self, &tmp);
    func_000D2760(&tmp, -1);
    return 0;
}
