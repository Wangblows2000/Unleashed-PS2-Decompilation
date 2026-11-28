#include "common.h"
extern "C" int func_00119AD0(void*);
extern "C" void func_00119170(void*, int, int*);
extern "C" f32 func_003FCDE0(char* a, void* b) {
    int n = func_00119AD0(b);
    if (n == 2) {
        int idx = 0;
        if (n >= 2) func_00119170(b, 2, &idx);
        int j = (u16)idx * 8; return *(f32*)(j + (int)a + 0xC);
    }
    return -1.0f;
}
