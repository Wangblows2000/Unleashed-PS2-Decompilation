#include "common.h"
struct N { char p0[0x1C]; N* next; char p1[0x4C - 0x20]; s32 key; };
struct P { char p0[0x1C]; N* n; };
struct T { s32 e; char* p; };
struct O { char p0[0x34]; s32 lo; };
extern "C" T* func_00157790(O* o, s32 i);
extern "C" T* func_00157770(O* o);
extern "C" s32 func_0011AB80(O* o, char* s);
extern char D_007AABF0[];
extern char D_007AAC20[];
extern "C" s32 func_001199F0(O* o, s32 idx, s32* out, s32 want) {
    T* t = idx >= 0 ? func_00157790(o, idx + o->lo - 1) : func_00157770(o);
    if (t->e != 0x0A008000) return func_0011AB80(o, D_007AABF0);
    *out = *(s32*)(t->p + 0x20);
    if (want) {
        N* n = ((P*)t->p)->n;
        do {
            if (n->key == want) return 0;
            n = n->next;
        } while (n);
        return func_0011AB80(o, D_007AAC20);
    }
    return 0;
}
