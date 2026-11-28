#include "common.h"
extern "C" int* func_004FA330(void* a, int b, int c);
extern "C" int func_004F7960(void* a);
extern "C" bool func_004F9100(void** s) {
    int* p = func_004FA330(*s, -1, -1);
    return !(*p < func_004F7960(s));
}
