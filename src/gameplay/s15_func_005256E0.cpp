#include "common.h"
extern int D_00873D88, D_00873D8C, D_00873D90;
extern "C" void func_005256E0(int a, int b) {
    if (D_00873D88 == a && D_00873D8C == b) return;
    D_00873D88 = a;
    D_00873D8C = b;
    D_00873D90 = 1;
}
