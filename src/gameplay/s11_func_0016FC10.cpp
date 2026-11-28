#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void*, const char*);
extern char D_007C2DD0[];
extern "C" void func_0016FC10(char* self) {
    func_000DB420(self + 0x60, D_007C2DD0);
    func_000DB420(self + 0x70, D_007C2DD0);
    *(s32*)(self + 0x80) = 0;
    *(s32*)(self + 0x84) = 0;
    func_000DB420(self + 0x90, D_007C2DD0);
    *(u8*)(self + 0x5C) = 1;
}
