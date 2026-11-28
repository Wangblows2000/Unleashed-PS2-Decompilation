#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern u32 D_0087354C;
extern "C" C_0084A2C0 func_001F9D00(void* p);
extern "C" void func_003D6DE0(u32 a0, s32 a1, C_0084A2C0* a2);
extern "C" void func_003D7880(u8* self) {
    C_0084A2C0 t = func_001F9D00(self + 0xC0);
    func_003D6DE0(D_0087354C, *(s32*)(self + 0x19C), &t);
}
