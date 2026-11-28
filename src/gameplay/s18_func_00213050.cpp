#include "common.h"
class E { public: virtual void v0(); virtual void v1(void*, void*); };
struct El { E* e; s32 x; };
struct O { char p[0xB4]; s32 n; El* arr; };
extern "C" void func_00213050(O* o, void* a, void* b) {
    for (s32 i = o->n - 1; i >= 0; i--) {
        o->arr[i].e->v1(a, b);
    }
}
