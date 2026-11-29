#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" char D_00898630[];
extern "C" f32 D_0087391C;
extern "C" C_0084A2C0 func_000DB420(void*, void*);
extern "C" void func_004C9820(char* s) {
    func_000DB420(D_00898630, s);
    D_0087391C = -*(f32*)(s + 8);
}
