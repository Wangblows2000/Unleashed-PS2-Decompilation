#include "common.h"
extern "C" void* const D_007D4650[];
extern "C" void* const D_007D4664[];
extern "C" void* func_001F7DA0(void* p);
extern "C" char* func_000FDA10(void* p, s32 n);
extern "C" void func_003D7B70(void* d, s32 v, s32 n);
extern "C" void func_000DA540(void* d, void* s, void* v);
extern "C" void func_003252E0(char* self) {
    char* s = self;
    void* a = func_001F7DA0(D_007D4650[0]);
    void* b = func_001F7DA0(D_007D4664[0]);
    func_003D7B70(s + 0x4C, *(s32*)(func_000FDA10(func_000FDA10(a, 0), 0) + 0x14), 0);
    func_003D7B70(s + 0x6C, *(s32*)(func_000FDA10(func_000FDA10(b, 0), 0) + 0x14), 0);
    func_000DA540(s + 0x8C, s + 0x4C, func_000FDA10(a, 1));
    func_000DA540(s + 0xA4, s + 0x6C, func_000FDA10(b, 1));
}
