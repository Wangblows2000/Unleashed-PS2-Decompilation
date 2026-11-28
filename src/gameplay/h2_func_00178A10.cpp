#include "common.h"
extern "C" u32 func_00178A50(void* a);
extern "C" u32 func_00178A10(void* a, u32 b) {
    u32 d = func_00178A50(a);
    return 1u << (b % d);
}
