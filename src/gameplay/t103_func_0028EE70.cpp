#include "common.h"
struct Item { char pad[0x18]; s32 a18; s32 a1C; char pad2[0x144 - 0x20]; };
struct Grp { s32 n; Item* items; char pad[8]; };
struct E { char b[0x10]; };
struct O { char pad[0x24]; s32 n; E* arr; };
struct S;
extern "C" void func_0028F020(Grp* g, E* e);
struct S {
    s32 n; Grp* g;
    void Reset() {
        for (s32 i = 0; i < n; i++) {
            for (s32 j = 0; j < g[i].n; j++) {
                g[i].items[j].a1C = 0;
                g[i].items[j].a18 = 0;
            }
        }
    }
    s32 Count() {
        s32 c = 0;
        s32 j, i;
        for (i = 0; i < n; i++) {
            Grp* p = &g[i];
            for (j = 0; j < p->n; j++) {
                if (p->items[j].a18 != 0) c += 2;
            }
        }
        return c;
    }
};
extern "C" s32 func_0028EE70(S* s, O* o) {
    s->Reset();
    for (s32 i = 0; i < o->n; i++) {
        func_0028F020(&s->g[i], &o->arr[i]);
    }
    s32 c = s->Count();
    s->Reset();
    return c;
}
