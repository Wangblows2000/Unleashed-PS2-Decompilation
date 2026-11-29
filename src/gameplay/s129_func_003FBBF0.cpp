#include "common.h"
#define SINGLE(P, G, OBJ, CTOR, DTOR, A2) \
    if (!P) { \
        if (!G) { CTOR(OBJ); func_00539F80(OBJ, (void*)DTOR, A2); G = 1; } \
        P = (__typeof__(P))OBJ; \
    }
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_000D2F60(void*);
extern "C" void func_000D2F90();
extern "C" void func_000D3120(void*, s32);
extern "C" void func_000F6200(void*);
struct A { void* x; };
struct B { char pad[0x10]; A** p; };
struct Self { char pad[0xC]; B* b; };
extern "C" char D_008771D0[]; extern "C" char D_00891618[];
extern "C" void* D_00872C64; extern "C" s8 D_00872C54;
static inline void* getx(A* p) { return p ? p->x : 0; }
extern "C" void func_003FBBF0(Self* self) {
    A* v1 = *self->b->p;
    if (getx(v1)) func_000F6200(getx(v1));
    SINGLE(D_00872C64, D_00872C54, D_008771D0, func_000D2F60, func_000D2F90, D_00891618);
    func_000D3120(D_00872C64, 0xB);
    SINGLE(D_00872C64, D_00872C54, D_008771D0, func_000D2F60, func_000D2F90, D_00891618);
    func_000D3120(D_00872C64, 0x11);
}
