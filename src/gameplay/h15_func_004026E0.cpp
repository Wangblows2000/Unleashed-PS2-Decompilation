#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(void*);
extern s32 D_008735D4;
extern "C" void func_00401290(s32, u8, C_0084A2C0*);
extern "C" void func_004026E0(u8* self) {
    C_0084A2C0 tmp = func_001F9D00(self + 0xC0);
    func_00401290(D_008735D4, self[0x220], &tmp);
}
