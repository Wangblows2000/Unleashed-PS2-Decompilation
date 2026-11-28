#include "common.h"
extern "C" void func_00405D20(void*);
extern "C" s32 func_00405CD0(s32* a0) {
    s32 v = *a0;
    if (v == 2) {
        return 1;
    }
    if (v == 3) {
        return 1;
    }
    if (v == 0) {
        func_00405D20(a0);
    }
    return 0;
}
