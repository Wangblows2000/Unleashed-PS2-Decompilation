#include "common.h"
extern "C" const s16 D_00805BA8[];
extern "C" char* func_001F7D20(s32);
extern "C" char* func_000FDA10(char*, s32);
extern "C" void func_003D7B70(void*, s32, s32);
extern "C" void func_000DA540(void*, void*, void*);
extern "C" void func_003D7F10(void*, void*, s32);
extern "C" void func_003D8080(void*, s32, s32);
extern "C" void func_003D82B0(void*, s32);
extern "C" void func_003D8320(void*, f32);
extern "C" void func_004DE470(char* self) {
    char* r = func_001F7D20(D_00805BA8[0]);
    func_003D7B70(self + 0x1A4, *(s32*)(func_000FDA10(func_000FDA10(r, 0), 0) + 0x14), 1);
    func_000DA540(self + 0x1C4, self + 0x1A4, func_000FDA10(r, 1));
    func_003D7F10(self + 0x1DC, self + 0x1A4, 1);
    func_003D8080(self + 0x1DC, 0, *(s32*)(func_000FDA10(func_000FDA10(r, 2), 0) + 0x14));
    func_003D82B0(self + 0x1DC, 0);
    func_003D8320(self + 0x1DC, 0.0f);
}
