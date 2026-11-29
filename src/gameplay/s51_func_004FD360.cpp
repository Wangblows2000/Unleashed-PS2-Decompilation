#include "common.h"
extern "C" int func_004F73E0();
extern "C" int func_004F7930(int);
struct E { char b[292]; };
extern "C" char* func_004FD360(char* s, int i) {
    if (i == -1) {
        int j = func_004F7930(func_004F73E0());
        return s + j * 292 + 0x20;
    }
    return s + i * 292 + 0x20;
}
