#include "common.h"
struct RC { s32 unk0; s32 ref; };
struct Val { u32 type; union { f32 f; RC* p; } u; };
extern "C" void* func_0013EAE0(void* p, u32 oldsz, u32 newsz);
struct Vec { Val* data; u32 size; u32 cap; };
extern "C" Val* func_0012B0E0(Vec* v, const Val& t) {
    u32 n = v->size;
    u32 c = v->cap;
    if (c <= n) {
        u32 nc = n * 2;
        nc = nc ? nc : 4;
        v->data = (Val*)func_0013EAE0(v->data, c * sizeof(Val), nc * sizeof(Val));
        v->cap = nc;
    }
    Val* p = &v->data[v->size++];
    if (p) {
        p->type = t.type;
        p->u.f = t.u.f;
        if (p->type & 0x8000000) p->u.p->ref++;
    }
    return p;
}
