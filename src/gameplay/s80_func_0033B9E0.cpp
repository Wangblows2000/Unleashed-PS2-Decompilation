#include "common.h"
extern "C" void* D_00872F48;
extern "C" f32 func_0067B168();
extern "C" void func_002184A0(void* a, f32 lo, f32 hi, f32 v);
extern "C" void* func_001ED970(void* a);
extern "C" int func_003B31D0(void* a);
extern "C" void func_003B3220(void* a);
extern "C" void func_003400B0(void* a);
struct Obj { char pad[0x4C]; u8 f0 : 1; u8 f1 : 1; };
extern "C" void func_0033B9E0(char* self) {
    if (((Obj*)self)->f1) {
        func_002184A0(self + 0x1A4, 1.17549435e-38f, 3.4028235e38f, func_0067B168());
        func_002184A0(self + 0x1D8, 1.17549435e-38f, 3.4028235e38f, func_0067B168());
        func_002184A0(self + 0x18C, 1.17549435e-38f, 3.4028235e38f, func_0067B168());
        func_002184A0(self + 0x1BC, 1.17549435e-38f, 3.4028235e38f, func_0067B168());
        if (func_003B31D0(func_001ED970(D_00872F48))) func_003B3220(func_001ED970(D_00872F48));
        if (*(void**)(self + 0x1D4)) func_003400B0(*(void**)(self + 0x1D4));
    }
}
