#include "common.h"
extern "C" void func_002C4BA0(void*, int);
extern "C" void func_00504AE0(void*, int);
extern "C" void func_000D6BF0(void*);
class D1 { public: char pad[0x1BC]; virtual ~D1(); };
static inline void mid(D1* p) { delete p; }
static inline void dd(D1* p) { if (p) mid(p); }
struct T { char p0[4]; void* f4; D1* f8; void* fC; };
extern "C" T* func_002C2570(T* t, s16 n) {
    if (t) {
        if (t->f8) { delete t->f8; t->f8 = 0; }
        if (t->f4) { func_002C4BA0(t->f4, 1); t->f4 = 0; }
        if (t->fC) { func_00504AE0(t->fC, 1); t->fC = 0; }
        if (n > 0) func_000D6BF0(t);
    }
    return t;
}
