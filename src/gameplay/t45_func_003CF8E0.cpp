#include "common.h"
extern "C" const s32 D_007F2FB0[];
extern "C" void* func_001F7D20(int id);
extern "C" void* func_000FDA10(void* p, int i);
extern "C" void func_003D7B70(void* p, int v, int f);
extern "C" void func_000DA540(void* d, void* s, void* p);
extern "C" void func_003CF8E0(char* s) {
    void* r = func_001F7D20(D_007F2FB0[0]);
    void* t = func_000FDA10(func_000FDA10(r, 0), 0);
    func_003D7B70(s + 0x1A8, *(int*)((char*)t + 0x14), 0);
    func_000DA540(s + 0x1C8, s + 0x1A8, func_000FDA10(r, 1));
}
