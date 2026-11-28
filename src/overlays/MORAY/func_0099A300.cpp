#include "common.h"
struct P { u8 p[0x14]; s32 w14; };
struct Ob { virtual void v0(); virtual void v1(); virtual void v2(s32); };
struct S { u8 p0[0x174]; Ob o; u8 p1[0x190 - 0x178]; u8 u190[0x10]; };
extern "C" void* func_001F7C90(s32, s32);
extern "C" s32 func_00680488();
extern "C" P* func_000FDA10(void*, s32);
extern "C" void func_000DA520(void*, void*, void*);
extern "C" void func_0099A300(S* s) {
    void* h = func_001F7C90(1, 0x23);
    if (func_00680488() % 2 == 0) {
        s->o.v2(func_000FDA10(func_000FDA10(h, 0), 2)->w14);
        func_000DA520(s->u190, &s->o, func_000FDA10(h, 1));
    } else {
        s->o.v2(func_000FDA10(func_000FDA10(h, 0), 3)->w14);
        func_000DA520(s->u190, &s->o, func_000FDA10(h, 1));
    }
}
