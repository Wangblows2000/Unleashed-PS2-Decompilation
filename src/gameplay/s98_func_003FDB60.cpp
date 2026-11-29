#include "common.h"
extern "C" s32 func_003FE410();
extern "C" void* func_001F7D20(s32 a);
extern "C" u8* func_000FDA10(void* p, s32 i);
extern "C" void func_003D7B70(void* a, s32 b, s32 c);
extern "C" void func_000DA540(void* a, void* b, void* c);
extern "C" void func_003D7F10(void* a, void* b, s32 c);
extern "C" void func_003D8080(void* a, s32 b, s32 c);
extern "C" void func_003D82B0(void* a, s32 b);
extern "C" void func_003FDB60(u8* self) {
    void* s0 = func_001F7D20(func_003FE410());
    s32 r = *(s32*)(func_000FDA10(func_000FDA10(s0, 0), 0) + 0x14);
    func_003D7B70(self + 0x1C4, r, 1);
    func_000DA540(self + 0x1E4, self + 0x1C4, func_000FDA10(s0, 1));
    func_003D7F10(self + 0x1FC, self + 0x1C4, 1);
    func_003D8080(self + 0x1FC, 0, *(s32*)(func_000FDA10(func_000FDA10(s0, 2), 0) + 0x14));
    func_003D82B0(self + 0x1FC, 0);
}
