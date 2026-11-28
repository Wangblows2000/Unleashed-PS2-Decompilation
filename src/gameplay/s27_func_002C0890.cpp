#include "common.h"
extern "C" int func_002C0930(int);
extern "C" int func_002C0890(char* self, int k) {
    if (k == -1) {
        for (int i = 0; i < 2; i++) {
            int j = i << 2;
            int* p = (int*)((int)self + j + 0x1B0);
            if (func_002C0930(*p)) return *p;
        }
        return 0;
    }
    if (k >= 0 && k < 2) {
        int j = k << 2;
        return *(int*)(j + (int)self + 0x1B0);
    }
    return 0;
}
