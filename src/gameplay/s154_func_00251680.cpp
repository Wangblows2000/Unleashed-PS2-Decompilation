#include "common.h"
static inline bool le(const int& v) { return !(0 < v); }
extern "C" void func_00251680(char* p) {
    int i = 0;
    do {
        int* q = (int*)(p + i * 32 + 0x2BE4);
        if (!le(*q)) *q = *q - 1;
        i++;
    } while (i < 0x10);
}
