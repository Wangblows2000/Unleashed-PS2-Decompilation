#include "common.h"
extern "C" void* const D_00803868[];
extern "C" char* func_001F7D20(void* p);
extern "C" char* func_000FDA10(char* n, s32 i);
extern "C" void func_003D7B70(void* a, s32 b, s32 c);
extern "C" void func_000DA540(void* a, void* b, void* c);
extern "C" void func_003D7F10(void* a, void* b, s32 c);
extern "C" void func_003D8080(void* a, s32 b, s32 c);
extern "C" void func_003D82C0(void* a, s32 b);
extern "C" void func_003D84C0(void* a, f32 b);
extern "C" void func_003D85F0(void* a, s32 b);
extern "C" void func_003D8630(void* a, void* b);
extern "C" void func_003D8790(void* a, s32 b);
extern "C" void func_003D8750(void* a);
extern "C" void func_004C5720(char* self) {
    char* m = func_001F7D20(D_00803868[0]);
    *(u8*)(self + 0x262) = 0;
    for (s32 i = 0; i < 3; i++) {
        if (*(s32*)(self + (i << 2) + 0x19C) == 0) break;
        (*(u8*)(self + 0x262))++;
    }
    func_003D7B70(self + 0x1B8, *(s32*)(func_000FDA10(func_000FDA10(m, 0), 3) + 0x14), 1);
    func_000DA540(self + 0x1D8, self + 0x1B8, func_000FDA10(m, 1));
    func_003D7F10(self + 0x1F0, self + 0x1B8, 1);
    func_003D8080(self + 0x1F0, 0, *(s32*)(func_000FDA10(func_000FDA10(m, 2), 0) + 0x14));
    func_003D82C0(self + 0x1F0, 1);
    func_003D84C0(self + 0x1F0, 1.0f);
    func_003D7B70(self + 0x218, *(s32*)(func_000FDA10(func_000FDA10(m, 0), (u8)self[0x262] - 1) + 0x14), 1);
    func_000DA540(self + 0x238, self + 0x218, func_000FDA10(m, 1));
    func_003D85F0(self + 0x250, *(s32*)(func_000FDA10(func_000FDA10(m, 2), 1) + 0x14));
    func_003D8630(self + 0x250, self + 0x218);
    func_003D8790(self + 0x250, 1);
    func_003D8750(self + 0x250);
}
