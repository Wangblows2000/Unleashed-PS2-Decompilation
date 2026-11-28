#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void*, int);
extern "C" void func_0027CB40(char* self, int a1, int a2, int a3) {
    if (*(int*)(self + 0x4C)) {
        *(int*)(self + 0x4C) = 2;
        func_000DB420(self + 0x60, a1);
        func_000DB420(self + 0x70, a3);
    }
}
