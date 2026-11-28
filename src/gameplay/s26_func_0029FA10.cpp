#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void*, void*);
extern "C" char* func_0029FA10(char* a0, char* a1) {
    *(u8*)a0 = *(u8*)a1;
    func_000DB420(a0 + 0x10, a1 + 0x10);
    func_000DB420(a0 + 0x20, a1 + 0x20);
    func_000DB420(a0 + 0x30, a1 + 0x30);
    return a0;
}
