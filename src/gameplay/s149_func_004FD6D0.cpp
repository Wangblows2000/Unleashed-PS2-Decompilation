#include "common.h"
struct P { char pad[0x718]; unsigned short h; };
extern "C" P* func_004F73E0();
extern "C" int func_004F7930(P*);
extern "C" int func_004F7950(P*);
extern "C" void func_004FE090();
extern "C" void func_004FD6D0(char* t, int* p) {
    if (p[0]) {
        func_004FE090();
        if (p[0] == -0x78) *(int*)(t + 8) = -0xA0;
    } else {
        int x = func_004F7930(func_004F73E0());
        char* s = t + x * 292 + 0x20;
        s[0x11C] = (func_004F73E0()->h & 1) != 0;
        *(int*)(s + 0x118) = func_004F7950(func_004F73E0());
        s[0x11D] = (func_004F73E0()->h & 4) != 0;
        if (func_004F73E0()->h & 8) { int j = *(int*)(t + 0x18) * 40; *(unsigned*)(j + (int)s + 0x24) |= 1; }
        if (func_004F73E0()->h & 0x20) { int j = *(int*)(t + 0x18) * 40; *(unsigned*)(j + (int)s + 0x24) |= 2; }
    }
}
