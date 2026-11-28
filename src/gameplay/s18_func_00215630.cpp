#include "common.h"
extern "C" void* func_001EFA50(...);
extern "C" void func_005D10C0(void*, s32, s32, s32);
extern "C" void func_00215630(void* unused, s32 k) {
    switch (k) {
    case 0: func_005D10C0(func_001EFA50(), 7, 1, 0); break;
    case 1: func_005D10C0(func_001EFA50(), 6, 1, 0); break;
    case 2: func_005D10C0(func_001EFA50(), 1, 1, 0); break;
    }
}
