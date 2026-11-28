#include "common.h"
extern "C" int func_002C0930(int);
extern "C" int func_002C1900(char* self) {
    int r = 0;
    if (!func_002C0930(*(int*)(self + 0x1AC))) r = 1;
    if (!func_002C0930(*(int*)(self + 0x1B0))) r = 1;
    if (!func_002C0930(*(int*)(self + 0x1B4))) r = 1;
    return r;
}
