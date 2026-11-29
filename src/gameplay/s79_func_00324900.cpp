#include "common.h"
extern "C" void func_00324B60();
extern "C" void func_00324B70();
extern "C" void func_00324BF0();
extern "C" void func_00324C70();
extern "C" u16 D_00873338;
extern "C" u16 D_00873330;
extern "C" u16 D_007D4640[];
extern "C" void func_00324900(int m) {
    D_00873338 |= (u16)(1 << (u16)m);
    if (m == 1) func_00324B60();
    if (m == 2) func_00324B70();
    if (m == 3) func_00324BF0();
    if (m == 4) func_00324C70();
    int t = D_00873330; D_00873330 = t | D_007D4640[m];
}
