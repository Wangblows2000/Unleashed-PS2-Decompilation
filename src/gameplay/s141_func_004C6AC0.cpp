#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
extern S509 D_0087C600;
extern W19B D_008985D0;
extern S509* D_00873234;
extern s8 D_00872CEC;
extern "C" void func_002AF400();
extern "C" void func_002AF3C0(S509*);
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" void func_002AFBD0(S509*, int);
extern "C" void func_004C6AC0(char* self) {
    if (*(int*)(self + 0x1A0) != -1) {
        if (!D_00873234) {
            if (!D_00872CEC) {
                func_002AF3C0(&D_0087C600);
                func_00539F80(&D_0087C600, func_002AF400, &D_008985D0);
                D_00872CEC = 1;
            }
            D_00873234 = &D_0087C600;
        }
        func_002AFBD0(D_00873234, *(int*)(self + 0x1A0));
        *(int*)(self + 0x1A0) = -1;
    }
    if (*(int*)(self + 0x1A4) != -1) {
        if (!D_00873234) {
            if (!D_00872CEC) {
                func_002AF3C0(&D_0087C600);
                func_00539F80(&D_0087C600, func_002AF400, &D_008985D0);
                D_00872CEC = 1;
            }
            D_00873234 = &D_0087C600;
        }
        func_002AFBD0(D_00873234, *(int*)(self + 0x1A4));
        *(int*)(self + 0x1A4) = -1;
    }
}
