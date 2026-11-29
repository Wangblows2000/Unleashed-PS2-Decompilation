#include "common.h"
extern "C" void func_002C2510(void* p);
extern "C" void func_002C2570();
extern "C" void func_00539F80(void* p, void* f, void* d);
extern "C" void* func_0047D8A0();
extern "C" void func_0047DB30(void* a, int b);
extern "C" s8 func_0047DB20(void* a);
extern "C" void func_002C2780(void* a, int b);
extern "C" void func_00681230(void* o, void* a, ...);
extern "C" void func_00455F30(void* self, void* b, int c);
extern "C" char D_00874A00[];
extern "C" char D_00897CA0[];
extern "C" char D_007FB968[];
extern "C" void* D_00873264;
extern "C" s8 D_00872C2C;
static inline void* sing() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00897CA0);
            D_00872C2C = 1;
        }
        D_00873264 = D_00874A00;
    }
    return D_00873264;
}
extern "C" void func_004558D0(char* self) {
    int k = *(int*)(self + 0x17C);
    if (k < 0) return;
    switch (k) {
    case 0:
        func_0047DB30(func_0047D8A0(), 0);
        func_002C2780(sing(), 1);
        break;
    case 1:
        func_0047DB30(func_0047D8A0(), 1);
        func_002C2780(sing(), 0);
        break;
    case 2:
        func_0047DB30(func_0047D8A0(), 2);
        func_002C2780(sing(), 2);
        break;
    }
    s32 n = func_0047DB20(func_0047D8A0());
    unsigned i = 0;
    char buf[0x20];
    do {
        func_00681230(buf, D_007FB968, i + 1);
        if (i == n) func_00455F30(self, buf, 1);
        else func_00455F30(self, buf, 0);
        i++;
    } while (i < 3);
}
