#include "common.h"
typedef int u128 __attribute__((mode(TI)));
extern "C" u8 D_008A4330[];
extern "C" void func_00536A40(u128* out) {
    int a = (int)D_008A4330;
    out[0] = *(u128*)a;
    out[1] = *(u128*)(a + 16);
}
