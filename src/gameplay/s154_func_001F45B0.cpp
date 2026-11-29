#include "common.h"
extern "C" void func_00119B70(void*);
struct Z {};
static inline void* g(void* a1, Z) { func_00119B70(a1); return a1; }
extern "C" void* func_001F45B0(void* a0, void* a1) {
    return g(a1, Z());
}
