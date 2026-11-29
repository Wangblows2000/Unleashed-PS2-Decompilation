#include "common.h"
extern "C" f32 D_00870064;
extern "C" void func_002184A0(char*, f32, f32, f32);
extern "C" f32 func_0067B168();
extern "C" void func_003400B0(s32);
extern "C" void func_004A43D0(char* self) {
    if (*(u8*)(self + 0x18) && *(u8*)(self + 0x29)) {
        func_002184A0(self + 0x9C, 1.17549435e-38f, D_00870064, func_0067B168());
        func_003400B0(*(s32*)(self + 0x64));
    }
}
