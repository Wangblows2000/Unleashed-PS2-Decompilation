#include "common.h"
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_002C1850(void*);
extern "C" void func_002C0E30(void*, int);
extern "C" u8 D_00874A00[];
extern "C" u8 D_00898470[];
struct M { char p[8]; void* q; };
extern "C" M* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" int D_00767090[];
extern "C" s16 D_00873900;
extern "C" void func_004BDD40(int idx) {
    if (D_00873264 == 0) {
        if (D_00872C2C == 0) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00898470);
            D_00872C2C = 1;
        }
        D_00873264 = (M*)D_00874A00;
    }
    func_002C1850(D_00873264->q);
    if (D_00873264 == 0) {
        if (D_00872C2C == 0) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00898470);
            D_00872C2C = 1;
        }
        D_00873264 = (M*)D_00874A00;
    }
    func_002C0E30(D_00873264->q, D_00767090[idx]);
    D_00873900 = 0;
}
