#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void* a, s32 b);
extern "C" void func_00253880(char* s, s32 a) {
    for (s32 i = 0; i < 16; i++) {
        func_000DB420(s + i * 16 + 0x10, a);
    }
    func_000DB420(s + 0x110, a);
}
