#include "common.h"
extern "C" void func_002E1F60(void*, int);
extern "C" int func_002E20B0(void*);
extern "C" void func_0029E830(void*);
extern "C" int func_0029FBB0(char* a0, int a1) {
    int s1 = a1;
    char* s0 = *(char**)(a0 + 0x110);
    s0[6] = 0;
    func_002E1F60(s0 + 0xC, a1);
    func_002E1F60(s0 + 0x10, s1);
    func_002E1F60(s0 + 0x14, s1);
    *(s16*)(s0 + 4) = 0;
    if (func_002E20B0(s0 + 0xC) || func_002E20B0(s0 + 0x10) || func_002E20B0(s0 + 0x14))
        func_0029E830(s0);
    return 1;
}
