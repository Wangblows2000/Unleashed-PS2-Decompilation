#include "common.h"
struct R { char pad[0x14]; int f; };
extern "C" s16 D_007F9A58[];
extern "C" void* func_001F7D20(s16 a);
extern "C" R* func_000FDA10(void* a, int b);
extern "C" void func_003D7B70(void* a, int b, int c);
extern "C" void func_000DA540(void* a, void* b, void* c);
extern "C" void func_003D85F0(void* a, int b);
extern "C" void func_003D8630(void* a, void* b);
extern "C" void func_003D8790(void* a, int b);
extern "C" void func_003D8750(void* a);
extern "C" void func_00432BF0(char* c) {
    void* s = func_001F7D20(D_007F9A58[*(int*)(c + 0x19C)]);
    func_003D7B70(c + 0x1CC, func_000FDA10(func_000FDA10(s, 0), 0)->f, 1);
    func_000DA540(c + 0x1EC, c + 0x1CC, func_000FDA10(s, 1));
    func_003D85F0(c + 0x204, func_000FDA10(func_000FDA10(s, 2), 0)->f);
    func_003D8630(c + 0x204, c + 0x1CC);
    func_003D8790(c + 0x204, 1);
    func_003D8750(c + 0x204);
}
