#include "common.h"
struct S44P { char pad[0x1A0]; s32 i; char pad1[0x10]; char a[0x20]; char b[0x20]; };
extern "C" s16 D_007FB1E0[];
extern "C" void* func_001F7D20(s32);
extern "C" void* func_000FDA10(void*, s32);
extern "C" void func_003D7B70(void*, void*, s32);
extern "C" void func_000DA540(void*, void*, void*);
extern "C" void func_0044C280(S44P* self) {
    void* a = func_001F7D20(D_007FB1E0[self->i * 10]);
    void* b = func_000FDA10(func_000FDA10(a, 0), 0);
    func_003D7B70(self->a, *(void**)((char*)b + 0x14), 0);
    void* c = func_000FDA10(a, 1);
    func_000DA540(self->b, self->a, c);
}
