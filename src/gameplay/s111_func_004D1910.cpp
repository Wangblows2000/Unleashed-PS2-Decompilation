#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void func_001099B0(void*, s32, s32);
extern "C" C_0084A2C0 func_000DB420(void*, s32);
extern "C" s32 func_004D1910(char* s, char* p) {
    if (*(s32*)(p + 0x14) != 0) {
        func_001099B0(s, 1, 1);
        func_001099B0(s, 2, 0);
    } else {
        func_001099B0(s, 1, 0);
        func_001099B0(s, 2, 0);
    }
    func_000DB420(s + 0x1F0, *(s32*)(p + 0x10));
    if (*(u8*)(s + 0x1E0) == 1) {
        *(u8*)(s + 0x1E0) = 0;
        *(u8*)(s + 0x1E1) = 0;
    }
    return 1;
}
