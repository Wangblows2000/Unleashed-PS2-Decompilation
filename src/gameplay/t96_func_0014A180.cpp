#include "common.h"
class UnkVirt_0014A180 {
public:
    virtual void v0();
    virtual void v1();
    s32 rc;
};
union U { f32 f; UnkVirt_0014A180* obj; };
struct Raw { u32 type; U u; };
struct Val : Raw {
    Val(const Val& o) { type = o.type; u = o.u; if (type & 0x08000000) u.obj->rc++; }
    ~Val() { if (type & 0x08000000) { if (--u.obj->rc == 0) u.obj->v1(); } }
    Val& operator=(const Val& o) {
        U oldu = u;
        u32 oldt = type;
        u = o.u;
        type = o.type;
        if (type & 0x08000000) u.obj->rc++;
        if (oldt & 0x08000000) { if (--oldu.obj->rc == 0) oldu.obj->v1(); }
        return *this;
    }
};
struct Node { Val key; s32 f8; Node* next; };
struct Tab { char pad0[4]; s32 count; char pad8[4]; Node* free; Node** buckets; };
extern "C" Val D_00872DC0;
extern "C" Node* func_0014A580(Tab*, void*, s32*, Node**, s32);
extern "C" s32 func_0014A180(Tab* s, void* k) {
    s32 b;
    Node* prev;
    Node* n = func_0014A580(s, k, &b, &prev, 0);
    if (n) {
        if (--n->f8 == 0) {
            Val key(n->key);
            if (prev) prev->next = n->next;
            else s->buckets[b] = n->next;
            n->next = s->free;
            s->free = n;
            s->count--;
            n->key = D_00872DC0;
            return 1;
        }
    }
    return 0;
}
