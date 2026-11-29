#include "common.h"
extern "C" void* D_00872F48;
extern "C" void* func_001ED750(void* a, s32 b, s32 c);
extern "C" s32 func_0092B340(char* p, void** q) {
    void* v = *q;
    void* r = func_001ED750(D_00872F48, 0, 0);
    if (r == v) {
        *(s32*)(p + 0xD90) = 1;
    }
    return 1;
}
