#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void* p, int v);
extern "C" void func_001E6E80(char* self, int a, int b, int c, f32* f) {
    func_000DB420(self + 0x1270, a);
    func_000DB420(self + 0x1280, b);
    func_000DB420(self + 0x1290, c);
    *(f32*)(self + 0x12A0) = *f;
}
