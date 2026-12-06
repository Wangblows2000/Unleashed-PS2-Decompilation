#include "common.h"
struct K_0029C080 { s32 t; s32 bit; };
struct E_0029C080 { s32 n; s32 off; };
struct GI_0029C080 { s32 a; s32 bit; };
struct G_0029C080 { GI_0029C080* p; u32 mask; };
struct S_0029C080 {
    char* base;
    s32 count;
    s32 first;
    s32 ngroups;
    void* f10;
    E_0029C080* entries;
    G_0029C080* groups;
    s32 cur;
};

extern "C" u32 func_0029C080(S_0029C080* s, u32 r, s32 key, s32 shift, f32 time) {
    if (s->cur != key && s->f10) {
        r = 0;
        for (s32 i = 0; i < s->ngroups; i++) {
            s32 b = s->groups[i].p->bit;
            r |= 1 << (b + shift);
        }
    }
    s->cur = key;
    if (key - s->first >= s->count) return r;
    if (s->cur < 0) return r;
    E_0029C080* e = (s->entries + s->cur) - s->first;
    if (!e->n) return r;
    s32 t = (s32)time;
    K_0029C080* k = (K_0029C080*)(s->base + e->off);
    for (s32 j = 0; j < e->n; j += 2, k++) {
        if (t < k->t) break;
        u32 bit = 1 << (k->bit + shift);
        for (s32 g = 0; g < s->ngroups; g++) {
            if (bit & s->groups[g].mask) {
                r &= ~s->groups[g].mask;
                r |= bit;
                break;
            }
        }
    }
    return r;
}
