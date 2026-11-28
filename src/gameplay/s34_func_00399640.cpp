#include "common.h"
extern "C" s16 D_007EF870[];
extern "C" void* func_001F7D20(s32 a);
extern "C" char* func_000FDA10(void* a, s32 b);
extern "C" void func_003D7B70(void* a, s32 b, s32 c);
extern "C" void func_000DA540(void* a, void* b, void* c);
extern "C" void func_00399640(char* t) {
    void* s = func_001F7D20(D_007EF870[*(s32*)(t + 0x1A0)]);
    char* w = func_000FDA10(func_000FDA10(s, 0), 0);
    func_003D7B70(t + 0x1A4, *(s32*)(w + 0x14), 1);
    func_000DA540(t + 0x1C4, t + 0x1A4, func_000FDA10(s, 1));
}
