#include "common.h"
extern "C" char* func_000FD9C0(void* p, int i);
extern "C" int func_0043D5D0(char* s) {
    register char* r = func_000FD9C0(func_000FD9C0(s + 0x34, 0), 0);
    return *(int*)(r + 0x14);
}
