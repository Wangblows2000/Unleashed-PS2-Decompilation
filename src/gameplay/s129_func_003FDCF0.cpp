#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" s32 func_001F8410();
extern "C" f32 func_003FE600(void* s);
extern "C" C_0084A2C0 func_003FE440(void* s);
extern "C" C_0084A2C0 func_003FE500(void* s);
extern "C" C_0084A2C0 func_0016F6D0(f32 f, const C_0084A2C0& v);
extern "C" C_0084A2C0 func_000DB420(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" void func_003FDCF0(char* self) {
    if (func_001F8410()) {
        *(f32*)(self + 0x228) = func_003FE600(self);
        func_000DB420(*(C_0084A2C0*)(self + 0x230), func_0016F6D0(*(f32*)(self + 0x228), func_003FE440(self)));
        func_000DB420(*(C_0084A2C0*)(self + 0x240), func_0016F6D0(*(f32*)(self + 0x228), func_003FE500(self)));
    } else {
        *(f32*)(self + 0x228) = 1.0f;
        func_000DB420(*(C_0084A2C0*)(self + 0x230), func_003FE440(self));
        func_000DB420(*(C_0084A2C0*)(self + 0x240), func_003FE500(self));
    }
}
