#include "common.h"
extern "C" void func_005358C0(void);
extern "C" void func_005281E0(void);
extern "C" void func_0051EAE0(int, int);
extern int D_00872888;
extern int D_0089C180[3];
extern int D_0089C184[3];
extern int D_0089C18C[3];
extern "C" void func_0051EC70(int a, int b) {
    if (b) {
        func_005358C0();
        func_005281E0();
        if (D_00872888) func_0051EAE0(0, 0);
        D_0089C180[0] = a;
        D_0089C184[0] = a + b;
        D_0089C18C[0] = b;
    }
}
