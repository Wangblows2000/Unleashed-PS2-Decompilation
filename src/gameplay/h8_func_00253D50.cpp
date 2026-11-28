#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(int, int);
extern "C" void func_00253D50(u32* self, int a1) {
    *self = *self | 0x10;
    func_000DB420((int)((char*)self + 0x50), a1);
}
