#include "common.h"
struct Sub { s32 v[6]; };
struct Ent {
    u16 id; s16 b; s16 c; s16 d; s32 e; f32 f;
    Sub sub;
    s32 g; s32 h; u16 i; u16 j; u16 k; u16 l; s32 m;
    Ent& operator=(const Ent& o) {
        id = o.id; b = o.b; c = o.c; d = o.d; e = o.e; f = o.f;
        sub = o.sub;
        g = o.g; h = o.h; i = o.i; j = o.j; k = o.k; l = o.l; m = o.m;
        return *this;
    }
};
struct Tbl { char pad[0xC]; Ent* ents; u32 n; };
struct Obj {
    char pad[0x88];
    Ent cur;
    char pad2[0xD0 - 0xC4];
    Tbl* tbl;
};
extern "C" int func_0010D550(Obj* o, u16 id) {
    for (u32 i = 0; i < o->tbl->n; i++) {
        Ent* e = &o->tbl->ents[i];
        if (id == e->id) {
            o->cur = *e;
            return 1;
        }
    }
    return 0;
}
