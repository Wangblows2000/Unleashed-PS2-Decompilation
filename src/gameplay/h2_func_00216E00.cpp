#include "common.h"
extern "C" void func_00216E70(void** a);
extern "C" s32 func_00216E00(void** a, void* b) {
    if (b == 0) {
        return 0;
    }
    if (*a != 0) {
        func_00216E70(a);
    }
    *a = b;
    return 1;
}
