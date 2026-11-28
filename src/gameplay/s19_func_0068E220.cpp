#include "common.h"
extern "C" void func_000FD090(char*);
extern "C" char* func_000D6BD0(s32);
extern "C" char* func_00216C70(char*);
extern "C" char* func_0068E220(char* t) {
    func_000FD090(t);
    *(s32*)(t + 0x2C) = 0; *(s32*)(t + 0x30) = 0; *(s32*)(t + 0x74) = 0; *(u8*)(t + 0x78) = 0;
    char* m = func_000D6BD0(0x18);
    if (m) m = func_00216C70(m);
    *(char**)(t + 0x2C) = m;
    return t;
}
