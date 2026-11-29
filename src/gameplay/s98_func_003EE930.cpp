#include "common.h"
extern "C" s16 D_007F5290[];
extern "C" void* func_001F7D20(s32 a);
extern "C" u8* func_000FDA10(void* p, s32 i);
extern "C" void func_003D7B70(void* a, s32 b, s32 c);
extern "C" void func_000DA540(void* a, void* b, void* c);
extern "C" void func_003D7F10(void* a, void* b, s32 c);
extern "C" void func_003D8080(void* a, s32 b, s32 c);
extern "C" void func_003D82B0(void* a, s32 b);
extern "C" void func_003D82C0(void* a, s32 b);
extern "C" void func_003D84C0(void* a, f32 b);
extern "C" void func_003EE930(u8* self) {
    void* s0 = func_001F7D20(*(s16*)((u8*)D_007F5290 + (((s8*)self)[0x1D0] << 2)));
    s32 r = *(s32*)(func_000FDA10(func_000FDA10(s0, 0), 0) + 0x14);
    func_003D7B70(self + 0x170, r, 1);
    func_000DA540(self + 0x190, self + 0x170, func_000FDA10(s0, 1));
    func_003D7F10(self + 0x1A8, self + 0x170, 1);
    func_003D8080(self + 0x1A8, 0, *(s32*)(func_000FDA10(func_000FDA10(s0, 2), 0) + 0x14));
    func_003D82B0(self + 0x1A8, 0);
    func_003D82C0(self + 0x1A8, 1);
    func_003D84C0(self + 0x1A8, 1.0f);
}
