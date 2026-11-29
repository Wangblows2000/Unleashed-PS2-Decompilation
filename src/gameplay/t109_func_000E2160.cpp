#include "common.h"
struct Ent28 { u32 mask; u32 type; char pad[0x14]; };
struct Grp { char pad[8]; Ent28* arr; u32 n; };
class UnkVirt_000E2160 {
public:
    u32 m0; u32 m4; u32 m8; char pad0C[8]; s32 m14[32]; char pad94[0x100 - 0x94]; s32 m100; Grp grp[1];
    virtual void v0(Grp* g, void* a, u32 i);
    virtual void v1(Grp* g, void* a, u32 i);
    virtual void v2(Grp* g, void* a, u32 i);
    virtual void v3(Grp* g, void* a, u32 i);
    virtual void v4(Grp* g, void* a, u32 i);
    virtual void v5(Grp* g, void* a, u32 i);
};
extern "C" void func_000E1340(UnkVirt_000E2160* s, void* a);
extern "C" void func_000E2160(UnkVirt_000E2160* s, s32 idx, void* a) {
    func_000E1340(s, a);
    s->m100 = idx;
    u32 i;
    u32 mask;
    Grp* g = &s->grp[idx];
    mask = 0;
    for (i = 0; i < g->n; i++) {
        Ent28* e = &g->arr[i];
        mask |= e->mask;
        switch (e->type) {
        case 0: s->v0(g, a, i); break;
        case 1: s->v1(g, a, i); break;
        case 2: s->v2(g, a, i); break;
        case 3: s->v3(g, a, i); break;
        case 4: s->v4(g, a, i); break;
        case 5: s->v5(g, a, i); break;
        }
    }
    for (u32 b = 0; b < 32; b++) {
        u32 bit = 1 << b;
        if (!(mask & bit)) {
            s->m0 &= ~bit;
            s->m8 &= ~bit;
            s->m4 |= bit;
            s->m14[b] = 0;
        }
    }
}
