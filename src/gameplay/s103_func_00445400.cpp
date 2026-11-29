#include "common.h"
extern "C" f32 D_00870064;
extern "C" int func_00216E60(char*);
extern "C" void func_002184A0(char*, f32, f32, f32);
extern "C" f32 func_0067B168();
extern "C" int func_003ADD20(char*);
extern "C" void func_00445400(char* self) {
    if (func_00216E60(self + 0x80C)) {
        func_002184A0(self + 0x80C, 0.0f, 1.0f, 1.0f);
        func_002184A0(self + 0x80C, 1.0f, D_00870064, func_0067B168());
    }
    if (func_00216E60(self + 0x824)) {
        func_002184A0(self + 0x824, 0.0f, 1.0f, 1.0f);
        func_002184A0(self + 0x824, 1.0f, D_00870064, func_0067B168());
    }
    if (func_003ADD20(self)) {
        func_002184A0(self + 0x2C0, 0.0f, 1.0f, 1.0f);
        func_002184A0(self + 0x2C0, 1.0f, D_00870064, func_0067B168());
    }
}
