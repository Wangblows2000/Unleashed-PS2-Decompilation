#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" char D_007C2DD0[];
extern "C" C_0084A2C0 func_000DB420(void*, void*);
extern "C" void func_001E2420(char* s) {
    *(int*)(s + 0xF90) = 0;
    func_000DB420(s + 0xFA0, D_007C2DD0);
    *(int*)(s + 0xFB0) = 0;
    *(int*)(s + 0xFB4) = 0;
}
