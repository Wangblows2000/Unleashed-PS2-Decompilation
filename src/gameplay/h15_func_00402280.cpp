#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" s32 func_001F81F0(C_0084A2C0*, f32);
extern "C" void func_00402280(u8* self) {
    s32 r;
    {
        C_0084A2C0 tmp = func_001F9D00(self + 0xC0);
        r = func_001F81F0(&tmp, *(f32*)(self + 0x228));
    }
    if (r == 0) {
        self[0x221] = 0;
        self[0x222] = 0;
    }
}
