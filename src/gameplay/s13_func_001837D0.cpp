#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(char*, char*);
extern "C" void func_001837D0(char* self, char* s) {
    *(u8*)(self + 0x240) = *(u8*)s;
    func_000DB420(self + 0x250, s + 0x10);
    func_000DB420(self + 0x260, s + 0x20);
    *(int*)(self + 0x270) = *(int*)(s + 0x30);
    *(int*)(self + 0x280) = 0;
}
