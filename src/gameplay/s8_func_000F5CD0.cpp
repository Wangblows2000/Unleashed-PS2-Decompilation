#include "common.h"
struct Q8 { int a, b; };
extern "C" void func_0029D540(int);
extern "C" void func_000F6240(void*, f32, f32);
extern "C" void func_000F62A0(void*, f32, f32, f32, f32, Q8*, int);
extern "C" void func_000F6260(void*);
extern "C" void func_000F6280(void*);
extern f32 D_008709F0;
extern f32 D_008709FC;
extern f32 D_00870A00;
extern Q8 D_008709F8;
extern int D_00872D58;
extern u8 D_00872D54;
extern "C" void func_000F5CD0(char* self) {
    func_0029D540(*(int*)(self + 0xDC));
    func_000F6240(self, D_008709F0, 1.0f);
    func_000F62A0(self, D_008709FC, D_00870A00, (f32)D_00872D58, -1.0f, &D_008709F8, 0);
    if (D_00872D54) {
        func_000F6260(self);
    } else {
        func_000F6280(self);
    }
    *(int*)(self + 0x1E4) = 0;
}
