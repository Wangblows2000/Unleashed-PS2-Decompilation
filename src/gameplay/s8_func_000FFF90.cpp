#include "common.h"
extern "C" int func_00522DE0();
extern "C" void func_00522DD0(void*);
extern "C" int func_000FF650(char*);
extern int D_00872D7C;
extern int D_0087C848[];
extern int D_0087C84C[];
extern int D_0087C850[];
extern long D_0076BA90[];
extern long D_008A43B0[];
extern long D_008A43B8[];
extern "C" void func_000FFF90(int a, int b, int c) {
    if (a) {
        D_00872D7C = func_00522DE0();
        D_0087C848[0] = a;
        D_0087C84C[0] = b;
        D_0087C850[0] = c;
        func_00522DD0((void*)func_000FF650);
    }
    D_008A43B0[0] = 0;
    D_008A43B8[0] = D_0076BA90[0];
}
