#include "common.h"
struct T32 { void* p; char pad[16]; };
struct M32 { char b[0x20]; };
struct O32 { char pad[0x1A0]; s32 idx; char pad2[0x1BC - 0x1A4]; M32 m1; M32 m2; };
extern T32 D_007D4650[];
extern "C" void* func_001F7DA0(void*);
extern "C" char* func_000FDA10(void*, s32);
extern "C" void func_003D7B70(void*, s32, s32);
extern "C" void func_000DA540(void*, void*, void*);
extern "C" void func_003262D0(O32* self) {
    void* s = func_001F7DA0(D_007D4650[self->idx].p);
    char* t = func_000FDA10(func_000FDA10(s, 0), 0);
    func_003D7B70(&self->m1, *(s32*)(t + 0x14), 0);
    func_000DA540(&self->m2, &self->m1, func_000FDA10(s, 1));
}
