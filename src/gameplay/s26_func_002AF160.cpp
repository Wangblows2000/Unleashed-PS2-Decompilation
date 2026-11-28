#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void*, void*);
extern "C" void func_00279C30(void*, void*);
extern "C" void func_0027CB40(void*, void*, void*, void*);
extern "C" u8 D_007C2DD0[];
extern "C" void func_002AF160(char* p, void* a1, void* a2) {
    func_000DB420(p + 0x10, a1);
    func_00279C30(p + 0x30, p + 0x10);
    func_0027CB40(p + 0x70, p + 0x10, a2, D_007C2DD0);
}
