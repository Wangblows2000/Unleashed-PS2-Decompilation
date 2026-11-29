#include "common.h"
extern "C" u8 D_00874A00[];
extern "C" s8 D_00872C2C;
extern "C" char* D_00873264;
extern "C" void func_002C2510(void* p);
extern "C" void func_00539F80(void* p, void* f, void* d);
extern "C" void func_002C1980(void* a, void* b);
extern "C" void func_002C2570();
extern "C" u8 D_00891570[];
extern "C" void func_003F3590(u32* t) {
    if (D_00873264 == 0) {
        if (D_00872C2C == 0) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00891570);
            D_00872C2C = 1;
        }
        D_00873264 = (char*)D_00874A00;
    }
    void* a = *(void**)(D_00873264 + 8);
    void* b;
    if (t[0] & 1) b = (void*)t[2];
    else b = (char*)t + 1;
    func_002C1980(a, b);
}
