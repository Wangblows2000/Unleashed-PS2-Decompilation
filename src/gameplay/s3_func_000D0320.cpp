#include "common.h"
extern "C" void func_000D0320(char* a, int i, int v) {
    if (i >= 0) {
        if (i < 0x1A) a[i] = v;
        else if (i < 0x21) { char* p = (char*)(i * 4); *(int*)(p + (int)a - 0x50) = v; }
    }
}
