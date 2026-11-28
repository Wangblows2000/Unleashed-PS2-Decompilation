#include "common.h"
extern "C" unsigned func_002173B0(void* a, void* b);
extern "C" unsigned func_00217440(void* a, void* b, void* c);
extern char D_008166F8[];
extern "C" bool func_00514350(void* a, void* b) {
    return !func_002173B0(a, b) && func_00217440(a, b, D_008166F8) != 0;
}
