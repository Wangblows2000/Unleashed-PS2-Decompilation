#include "common.h"
extern "C" void func_0011A930(void* a, void* b, s64* out);
extern "C" void SquirrelObject_ConstructFromHandle(void* self, s64 v);
extern "C" void func_001F45E0(void* self, void* unused, void* a2, void* a3) {
    s64 t;
    func_0011A930(a2, a3, &t);
    SquirrelObject_ConstructFromHandle(self, t);
}
