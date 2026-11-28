#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void*, int);
extern "C" void func_002E9470(char* p, int a, int b, f32 f) {
    func_000DB420(p, a);
    func_000DB420(p + 0x10, b);
    *(f32*)(p + 0x20) = f;
}
