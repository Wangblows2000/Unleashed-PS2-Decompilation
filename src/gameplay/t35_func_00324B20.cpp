#include "common.h"
extern "C" u16 D_00873338;
extern "C" bool func_00324B20(u16 bit) {
    u32 v = D_00873338;
    return (v & (1 << bit)) != 0;
}
