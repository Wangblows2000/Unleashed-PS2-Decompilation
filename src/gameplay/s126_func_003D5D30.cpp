#include "common.h"
extern "C" void* func_001F7D20(int);
extern "C" void* func_000FDA10(void*, int);
extern "C" void func_003D7B70(void*, int, int);
extern "C" void func_000DA540(void*, void*, void*);
extern "C" void func_003D7F10(void*, void*, int);
extern "C" void func_003D8080(void*, int, int);
extern "C" void func_003D82B0(void*, int);
extern "C" void func_003D83D0(void*, f32);
struct E { int p; char pad[0x18 + 4 - 4]; };
struct T { int a[7]; };
extern "C" u8 D_007F3410[];
extern "C" void func_003D5D30(char* t) {
    int i = *(int*)(t + 0x19C);
    void* s = func_001F7D20(*(int*)(D_007F3410 + i * 28));
    void* r = func_000FDA10(s, 0);
    func_003D7B70(t + 0x1B8, *(int*)((char*)func_000FDA10(r, 0) + 0x14), 1);
    func_000DA540(t + 0x1D8, t + 0x1B8, func_000FDA10(s, 1));
    func_003D7F10(t + 0x1F0, t + 0x1B8, 2);
    func_003D8080(t + 0x1F0, 0, *(int*)((char*)func_000FDA10(func_000FDA10(s, 2), 0) + 0x14));
    func_003D8080(t + 0x1F0, 1, *(int*)((char*)func_000FDA10(func_000FDA10(s, 2), 1) + 0x14));
    func_003D82B0(t + 0x1F0, 1);
    func_003D83D0(t + 0x1F0, 0.0f);
}
