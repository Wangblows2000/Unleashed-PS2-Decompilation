#include "common.h"
extern "C" bool func_002C0AE0(char* p) {
    bool r = 0;
    int x = *(int*)(p + 0x28);
    if (x >= 3 && x < 9) r = 1;
    return r;
}
