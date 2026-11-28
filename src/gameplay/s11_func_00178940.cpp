#include "common.h"
extern "C" u32 func_00178A50(void* t);
extern "C" u32 func_00178940(void* t, u32 n) {
    if (n % func_00178A50(t) != 0) return n / func_00178A50(t) + 1;
    return n / func_00178A50(t);
}
