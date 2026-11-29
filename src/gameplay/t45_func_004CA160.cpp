#include "common.h"
extern "C" const s16 D_00803E78[];
extern "C" void* func_001F7D20(int id);
extern "C" void* func_000FDA10(void* p, int i);
extern "C" void func_003D7B70(void* p, int v, int f);
extern "C" void func_000DA540(void* d, void* s, void* p);
extern "C" void func_004CA160(char* s) {
    void* r = func_001F7D20(D_00803E78[0]);
    void* t = func_000FDA10(func_000FDA10(r, 0), 0);
    func_003D7B70(s + 0x19C, *(int*)((char*)t + 0x14), 0);
    func_000DA540(s + 0x1BC, s + 0x19C, func_000FDA10(r, 1));
}
