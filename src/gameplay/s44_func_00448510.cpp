#include "common.h"
struct S44K { char pad[0x19C]; s32 i; char a[0x20]; char b[0x20]; };
extern "C" u8 D_007FAC20[];
extern "C" void* func_001F7D20(void*);
extern "C" void* func_000FDA10(void*, s32);
extern "C" void func_003D7B70(void*, void*, s32);
extern "C" void func_000DA540(void*, void*, void*);
extern "C" void func_00448510(S44K* self) {
    void* a = func_001F7D20(*(void**)(D_007FAC20 + (self->i << 4)));
    void* b = func_000FDA10(func_000FDA10(a, 0), 0);
    func_003D7B70(self->a, *(void**)((char*)b + 0x14), 1);
    void* c = func_000FDA10(a, 1);
    func_000DA540(self->b, self->a, c);
}
