#include "common.h"
extern "C" void func_005371B0(int);
extern "C" void func_00520A90(int);
extern "C" void func_00520B00(int);
extern int D_00873DCC;
extern int D_0089C960[3];
extern int D_0089C95C[3];
extern int D_0089C934[3];
extern "C" void func_005267A0(void) {
    if (D_00873DCC) {
        func_005371B0(D_00873DCC);
        D_00873DCC = 0;
    }
    if (D_0089C960[0] != 1) {
        func_00520A90(0);
        D_0089C960[0] = 0;
    }
    if (D_0089C95C[0] != 1) {
        func_00520B00(0);
        D_0089C95C[0] = 0;
    }
    D_0089C934[0] = 0;
}
