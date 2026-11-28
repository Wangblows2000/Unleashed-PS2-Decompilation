#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(int);
extern "C" void func_002519D0(u8* self, s32 v) {
    *(s32*)(self + 0x3CC) = v;
    func_000DB420((int)(self + 0x460));
}
