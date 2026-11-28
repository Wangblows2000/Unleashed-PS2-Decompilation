#include "common.h"
extern "C" void func_0024A700(char* p, int a) {
    if (!a) { *(int*)(p + 0x2640) = 0; if (*(u8*)(p + 0x380)) *(u8*)(p + 0x380) = 0; }
    else *(int*)(p + 0x2640) = 1;
    *(u8*)(p + 0x381) = *(int*)(p + 0x2640);
}
