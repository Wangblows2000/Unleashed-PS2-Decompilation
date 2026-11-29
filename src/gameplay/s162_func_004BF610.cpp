#include "common.h"
extern "C" char* D_00803400[];
extern "C" char* D_00803418[];
extern "C" void* func_004C04D0(void* p);
extern "C" void* func_004C04F0(void* p);
extern "C" char* func_001F7D20(void* p);
extern "C" char* func_001F7DA0(void* p);
extern "C" char* func_000FDA10(void* p, int i);
extern "C" void func_003D7B70(void* p, int a, int b);
extern "C" void func_000DA540(void* p, void* a, void* b);
extern "C" void func_003D7F10(void* p, void* a, int b);
extern "C" void func_003D8080(void* p, int a, int b);
extern "C" void func_003D85F0(void* p, int a);
extern "C" void func_003D8630(void* p, void* a);
extern "C" int func_003D7DA0(void* p, void* a);
extern "C" void func_003D82B0(void* p, int a);
extern "C" void func_003D83D0(void* p, f32 a);
extern "C" void func_003D8790(void* p, int a);
extern "C" void func_003D87F0(void* p, f32 a);
extern "C" void func_003D87C0(void* p, int a);
extern "C" void func_003D8750(void* p);
extern "C" void func_004BF610(char* s) {
    char* r = func_001F7D20(func_004C04D0(s));
    int sel = 0;
    if (*(u8*)(s + 0x266) == 1) sel = 1;
    func_003D7B70(s + 0x1BC, *(int*)(func_000FDA10(func_000FDA10(r, 0), sel) + 0x14), 1);
    func_000DA540(s + 0x1DC, s + 0x1BC, func_000FDA10(r, 1));
    func_003D7F10(s + 0x1F4, s + 0x1BC, 1);
    func_003D8080(s + 0x1F4, 0, *(int*)(func_000FDA10(func_000FDA10(r, 2), 0) + 0x14));
    if (*(u8*)(s + 0x267) == 0) {
        char* q = func_001F7DA0(func_004C04F0(s));
        func_003D7B70(s + 0x21C, *(int*)(func_000FDA10(func_000FDA10(q, 0), 0) + 0x14), 1);
        func_000DA540(s + 0x23C, s + 0x21C, func_000FDA10(q, 1));
        func_003D85F0(s + 0x254, *(int*)(func_000FDA10(func_000FDA10(q, 2), 0) + 0x14));
        func_003D8630(s + 0x254, s + 0x21C);
    }
    *(int*)(s + 0x268) = func_003D7DA0(s + 0x1BC, D_00803400[0]);
    *(int*)(s + 0x26C) = func_003D7DA0(s + 0x1BC, D_00803418[0]);
    func_003D82B0(s + 0x1F4, 0);
    func_003D83D0(s + 0x1F4, 0.0f);
    if (*(int*)(s + 0x278) && *(u8*)(s + 0x267) == 0) {
        func_003D8790(s + 0x254, 1);
        func_003D87F0(s + 0x254, 0.0f);
        func_003D87C0(s + 0x254, 0);
        func_003D8750(s + 0x254);
    }
}
