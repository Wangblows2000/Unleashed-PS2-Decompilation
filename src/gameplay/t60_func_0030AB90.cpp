#include "common.h"
struct B { s8 c; };
struct Z {};
struct T { char b[0x8]; T(const T&); };
extern "C" int func_001F43F0(B z);
extern "C" T func_001F45E0(B z, void* a, void* b);
extern "C" void SquirrelObject_OperatorAssign(void* self, T* t);
extern "C" void SquirrelObject_Destruct(T* t, int f);
static inline T make(void* a, void* b, Z) { B k2 = {0}; return func_001F45E0(k2, a, b); }
extern "C" int func_0030AB90(void* self, void* a, void* b) {
    B k = {0};
    if (func_001F43F0(k)) {
        T t = make(a, b, Z());
        SquirrelObject_OperatorAssign(self, &t);
        SquirrelObject_Destruct(&t, -1);
        return 1;
    }
    return 0;
}
