#include "common.h"
extern "C" int func_003653F0(void* a, void* b);
extern "C" int func_003654F0(void* a, void* c);
extern "C" bool func_00365270(void* a, void* b, void* c) {
    if (func_003653F0(a, b) && func_003654F0(a, c)) return true;
    return false;
}
