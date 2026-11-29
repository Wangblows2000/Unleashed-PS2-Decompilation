#include "common.h"
extern "C" char D_0087F7B0[];
extern "C" char* D_008709D8[2];
extern "C" char* D_00754640[9];
extern "C" void* func_000E8D90(s32 n);
extern "C" s32 func_000E7D50(void* p);
extern "C" s32 func_0053B870(const char* s, void* x);
extern "C" s32 func_000E7490(void* p);
extern "C" void func_000E8D80(void* self, s32 n);
extern "C" s32 func_000E8D70(void* p);
extern "C" void func_000E8040(void* self, s32 n);
extern "C" void func_000E8C10(char* self) {
    s32 idx;
    void* x = func_000E8D90(1);
    idx = func_000E7D50(D_0087F7B0) != 0;
    if (idx >= 0 && !func_0053B870(D_008709D8[idx], x)) return;
    s32 j;
    void* y = func_000E8D90(2);
    j = -1;
    s32 c = func_000E7490(D_0087F7B0);
    switch (c) {
    case 0xA: j = 0; break;
    case 0x16: j = 1; break;
    case 0x28: j = 2; break;
    case 0x3A: j = 3; break;
    case 0x46: j = 4; break;
    case 0x4C: j = 5; break;
    case 0x57: j = 6; break;
    case 0x2E: j = 7; break;
    case 0x58: j = 8; break;
    }
    if (j >= 0 && !func_0053B870(D_00754640[j], y)) return;
    func_000E8D80(self, 1);
    *(s32*)(self + 0x48) = func_000E8D70(D_0087F7B0);
    func_000E8040(self, 0x1E);
}
