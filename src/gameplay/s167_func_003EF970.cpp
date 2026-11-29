#include "common.h"
extern void* D_00872F48;
extern "C" void* func_003F00A0();
extern "C" int func_0041FB70(void* m, int k);
extern "C" int func_003F00F0(char* s);
extern "C" void func_001EE010(void* p, u16 id);
extern "C" int func_003EF970(char* s) {
    if (func_0041FB70(func_003F00A0(), *(int*)(s + 0x194))) return func_003F00F0(s);
    func_001EE010(D_00872F48, *(u16*)(s + 0x1E6));
    return 1;
}
