#include "common.h"
extern "C" void func_000D0360(void*);
extern "C" void* D_00872C10;
extern "C" void* func_000D0400(char* s) {
    char* p = s + 0x20;
    do { func_000D0360(p); p += 0x80; } while (p < s + 0x220);
    char* q = s + 0x220;
    do { func_000D0360(q); q += 0x80; } while (q < s + 0x420);
    if (!D_00872C10) D_00872C10 = s;
    for (int i = 0; i < 4; i++) {
        char* a = s + i;
        a[4] = 0; a[0] = 0; a[8] = 0; a[0xC] = 0;
        *(int*)(s + (i << 2) + 0x10) = -1;
    }
    return s;
}
