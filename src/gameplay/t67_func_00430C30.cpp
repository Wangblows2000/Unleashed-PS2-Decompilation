#include "common.h"
extern "C" const s16 D_007F9840[];
extern "C" char* func_001F7D20(s32);
extern "C" char* func_000FDA10(char*, s32);
extern "C" void func_003D7B70(void*, s32, s32);
extern "C" void func_000DA540(void*, void*, void*);
extern "C" void func_003D7F10(void*, void*, s32);
extern "C" void func_003D8080(void*, s32, s32);
extern "C" void func_003D82B0(void*, s32);
extern "C" void func_003D83D0(void*, f32);
extern "C" void func_00430C30(char* self) {
    char* r = func_001F7D20(D_007F9840[0]);
    func_003D7B70(self + 0x1CC, *(s32*)(func_000FDA10(func_000FDA10(r, 0), 0) + 0x14), 1);
    func_000DA540(self + 0x1EC, self + 0x1CC, func_000FDA10(r, 1));
    func_003D7F10(self + 0x204, self + 0x1CC, 1);
    func_003D8080(self + 0x204, 0, *(s32*)(func_000FDA10(func_000FDA10(r, 2), 0) + 0x14));
    func_003D82B0(self + 0x204, 0);
    func_003D83D0(self + 0x204, 0.0f);
}
