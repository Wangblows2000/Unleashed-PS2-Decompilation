// two calls anded with string, bool result
// Names unknown.
#include "common.h"
extern "C" u8 D_008166D8[];
extern "C" int func_002173B0(void* a, void* b);
extern "C" int func_00217440(void* a, void* b, void* c);
extern "C" int func_00514570(void* a, void* b) {
    if (func_002173B0(a, b)) { if (func_00217440(a, b, D_008166D8)) return 1; }
    return 0;
}
