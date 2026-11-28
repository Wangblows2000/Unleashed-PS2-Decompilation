#include "common.h"
extern "C" void func_003D7DB0(void* a, int b, void* c, void* d);
extern "C" void func_004F4480(char* s) {
    int i = 0;
    do {
        func_003D7DB0(s + 0x1AC, *(int*)(s + 0x21C + i * 4), s + 0x230 + (i << 6), s + 0xC0);
        i++;
    } while (i < 4);
}
