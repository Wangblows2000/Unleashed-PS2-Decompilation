#include "common.h"
class UnkVirt_00164120 { public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void* v9(); };
struct N164120 { char pad[8]; UnkVirt_00164120* p; };
struct R164120 { char pad[8]; N164120* n; };
extern "C" s8 D_00872E08;
extern "C" char D_0087FD30[];
extern "C" char D_0087FD20[];
extern "C" char D_007AD4C0[];
extern "C" R164120* func_00164740(void*);
extern "C" void func_000DCC90(void*, const char*);
extern "C" void func_000D2760(void*, int);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void* func_00164120(void* self) {
    R164120* r = func_00164740(self);
    if (!r) {
        if (!D_00872E08) {
            func_000DCC90(D_0087FD30, D_007AD4C0);
            func_00539F80(D_0087FD30, (void*)func_000D2760, D_0087FD20);
            D_00872E08 = 1;
        }
        return D_0087FD30;
    }
    return r->n->p->v9();
}
