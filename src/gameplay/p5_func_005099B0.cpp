#include "common.h"
extern "C" void* Heap_Alloc(s32 sz, s32 a, s32 b, s32 c);
extern "C" void* func_000D6BE0(unsigned int n);
extern "C" void func_00509B70(void* s);
extern "C" void func_00509F70(void* s, void* a);
extern "C" s32 func_00528290(s32 a);
extern "C" s32 func_00528370(s32 a);
inline void* operator new[](unsigned int n) { return func_000D6BE0(n); }
struct S { char pad0[0xC]; s32 nC; char pad10[4]; s32 n14; s32 n18; s32 n1C; void** p20; };
extern "C" void func_005099B0(S* s, void* a) {
    func_00509B70(s);
    if (a) {
        func_00509F70(s, a);
        s->nC = 0;
        s->n1C = 1;
        s->p20 = new void*[s->n1C];
        s->p20[0] = Heap_Alloc(func_00528370(s->n14), 0, 0, 0);
        s->n18 = func_00528290(s->n14);
    }
}
