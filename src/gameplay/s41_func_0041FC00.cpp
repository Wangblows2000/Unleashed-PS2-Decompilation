#include "common.h"
extern "C" int func_0041FE80(void* self, int a, int b);
extern "C" int func_0041FC00(void* self) {
    int n = 0;
    int i = 0;
    do {
        if (func_0041FE80(self, 0, i)) n = (n + 1) & 0xFFFF;
        i = (i + 1) & 0xFFFF;
    } while (i < 0x60);
    return n;
}
