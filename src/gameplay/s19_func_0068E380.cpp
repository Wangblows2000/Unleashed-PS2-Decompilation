#include "common.h"
extern "C" s32 func_0068E480(char*);
extern "C" f32 func_0067B168();
extern "C" void func_002184A0(s32, f32, f32, f32);
extern f32 D_00870064;
extern "C" void func_0068E380(char* p) {
    if (func_0068E480(p)) {
        f32 v = func_0067B168();
        func_002184A0(*(s32*)(p + 0x2C), 1.17549435e-38f, D_00870064, v);
    }
}
