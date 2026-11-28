#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct T { f32 f[7]; };
extern "C" T D_007F3428[];
extern "C" int func_001F8410(void* a);
extern "C" C_0084A2C0 func_003D58D0(int a);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0& a, f32 b);
extern "C" C_0084A2C0 func_000DB420(void* a, const C_0084A2C0& b);
extern "C" void func_003D5E80(char* self) {
    if (func_001F8410(self)) {
        *(f32*)(self + 0x218) = D_007F3428[*(int*)(self + 0x19C)].f[0];
    } else {
        *(f32*)(self + 0x218) = 1.0f;
    }
    func_000DB420(self + 0x220, func_0016F6D0(func_003D58D0(*(int*)(self + 0x19C)), *(f32*)(self + 0x218)));
}
