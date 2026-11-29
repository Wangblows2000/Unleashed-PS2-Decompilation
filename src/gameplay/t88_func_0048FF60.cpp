#include "common.h"
class UnkVirt_0048FF60 { public: virtual ~UnkVirt_0048FF60(); u16 flags; s16 ref; };
extern "C" void func_000D6C10(void* p);
struct E { char pad[0x10]; void* p10; char pad2[4]; };
struct S {
    char pad[0xC];
    UnkVirt_0048FF60* pC;
    UnkVirt_0048FF60** arr;
    u32 n;
    E* ent;
    u32 nent;
};
inline void release(UnkVirt_0048FF60* p) {
    if (p->flags != 0) {
        if (--p->ref == 0) delete p;
    }
}
extern "C" void func_0048FF60(S* s) {
    for (u32 i = 0; i < s->n; i++) s->arr[i]->flags |= 1;
    if (s->arr) {
        func_000D6C10(s->arr);
        s->arr = 0;
    }
    s->n = 0;
    for (u32 j = 0; j < s->nent; j++) {
        if (s->ent[j].p10) {
            func_000D6C10(s->ent[j].p10);
            s->ent[j].p10 = 0;
        }
    }
    if (s->ent) {
        func_000D6C10(s->ent);
        s->ent = 0;
    }
    s->nent = 0;
    if (s->pC) {
        release(s->pC);
        s->pC = 0;
    }
}
