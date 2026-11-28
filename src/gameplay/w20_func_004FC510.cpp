// bounded table lookup else 0
// Names unknown.
#include "common.h"
extern "C" u8 D_007687E0[];
extern "C" int func_004FC510(int i) {
    if (i < 0 || i >= 6) return 0;
    return ((int*)D_007687E0)[i];
}
