#include "common.h"
struct R { char pad[0x14]; int f; };
extern "C" const s16 D_007D49C8[];
extern "C" void* func_001F7D20(int a);
extern "C" R* func_000FDA10(void* a, int b);
extern "C" void func_003D7B70(void* a, int b, int c);
extern "C" void func_000DA540(void* a, void* b, void* c);
extern "C" void func_003D7F10(void* a, void* b, int c);
extern "C" void func_003D8080(void* a, int b, int c);
extern "C" void func_003D82B0(void* a, int b);
extern "C" void func_003D83D0(void* a, f32 b);
extern "C" void func_0032BE60(char* c) {
    void* s = func_001F7D20(D_007D49C8[0]);
    func_003D7B70(c + 0x1A0, func_000FDA10(func_000FDA10(s, 0), 0)->f, 1);
    func_000DA540(c + 0x1C0, c + 0x1A0, func_000FDA10(s, 1));
    func_003D7F10(c + 0x1D8, c + 0x1A0, 5);
    func_003D8080(c + 0x1D8, 0, func_000FDA10(func_000FDA10(s, 2), 0)->f);
    func_003D8080(c + 0x1D8, 1, func_000FDA10(func_000FDA10(s, 2), 1)->f);
    func_003D8080(c + 0x1D8, 2, func_000FDA10(func_000FDA10(s, 2), 2)->f);
    func_003D8080(c + 0x1D8, 3, func_000FDA10(func_000FDA10(s, 2), 3)->f);
    func_003D8080(c + 0x1D8, 4, func_000FDA10(func_000FDA10(s, 2), 4)->f);
    func_003D82B0(c + 0x1D8, 0);
    func_003D83D0(c + 0x1D8, 0.0f);
}
