#include "common.h"
extern "C" int func_001FF1D0(int, int);
extern "C" int func_001EF830(void* self, int a, int b) {
    if (a == 1 || b == 1) return 0;
    if (func_001FF1D0(a, b) || func_001FF1D0(b, a)) return 1;
    return 0;
}
