#include "common.h"
extern "C" int func_002C1C00(int);
extern "C" int func_002C1BC0(char* p) {
    int r = 0;
    if (!func_002C1C00(*(int*)(p + 0x1B8))) r = 1;
    return r;
}
