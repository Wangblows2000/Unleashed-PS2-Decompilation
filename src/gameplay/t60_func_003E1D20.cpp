#include "common.h"
extern "C" void* func_00364F90();
extern "C" u16 func_0036A100(void* m, int id);
extern "C" int func_00365570(void* m, int id, u32 i);
extern "C" int func_003E1D20(u32 i, int id) {
    u16 n = func_0036A100(func_00364F90(), id);
    for (i = 0; i < n; i++) {
        if (func_00365570(func_00364F90(), id, i)) return 1;
    }
    return 0;
}
