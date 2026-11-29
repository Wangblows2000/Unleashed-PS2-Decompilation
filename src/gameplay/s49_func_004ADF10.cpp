#include "common.h"
extern "C" f32 D_00870064;
extern "C" int func_00216E60(char*);
extern "C" void func_00218430(char*);
extern "C" f32 func_0067B168();
extern "C" void func_002184A0(char*, f32, f32, f32);
extern "C" void func_004ADF10(char* self) {
    if (*(int*)(self + 0x4C)) {
        for (int i = 0; i < *(int*)(self + 0x50); i++) {
            char* p = *(char**)(self + 0x4C) + i * 24;
            if (func_00216E60(p)) {
                func_00218430(p);
                f32 f = func_0067B168();
                func_002184A0(p, 1.17549435e-38f, D_00870064, f);
            }
        }
    }
}
