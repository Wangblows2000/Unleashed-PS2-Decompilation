/*
 * func_0014A580 -- SLUS_218.46, 0x0014A580, 840 bytes. Names are placeholders.
 * Hash-map find-or-insert for a variant key {type, value}; types with bit 0x08000000 hold a
 * ref-counted object (count at +4, release through virtual slot 1). Grows the table through
 * func_0014A300 when full.
 */
#include "common.h"
class Obj { public: virtual void v0(); virtual void release(); s32 rc; };
union Val { f32 f; s32 i; Obj* p; };
struct Key {
    u32 type;
    Val v;
    Key(const Key& o) : type(o.type), v(o.v) { if (type & 0x08000000) v.p->rc++; }
    ~Key() { if (type & 0x08000000) { if (--v.p->rc == 0) v.p->release(); } }
    Key& operator=(const Key& o) {
        u32 ot = type;
        Val ov = v;
        v = o.v;
        type = o.type;
        if (type & 0x08000000) v.p->rc++;
        if (ot & 0x08000000) { if (--ov.p->rc == 0) ov.p->release(); }
        return *this;
    }
    s32 hash() const {
        s32 h;
        switch (type) {
        case 0x08000010: h = *(s32*)((char*)v.p + 0x18); break;
        case 0x05000004: h = (s32)v.f; break;
        case 0x01000008:
        case 0x05000002: h = v.i; break;
        default: h = v.i >> 3; break;
        }
        return h;
    }
};
struct Node { Key k; s32 f8; Node* next; };
struct Map { u32 cap; u32 count; s32 f8; Node* free; Node** buckets; };

extern "C" void func_0014A300(Map* m, u32 n);

extern "C" Node* func_0014A580(Map* m, const Key* key, u32* pIdx, Node** pPrev, int create) {
    *pIdx = (m->cap - 1) & Key(*key).hash();
    *pPrev = 0;
    Node* n;
    for (n = m->buckets[*pIdx]; n; n = n->next) {
        if (n->k.v.i == key->v.i && n->k.type == key->type) break;
        *pPrev = n;
    }
    if (!n && create) {
        if (m->cap == m->count) {
            func_0014A300(m, m->cap * 2);
            *pIdx = (m->cap - 1) & Key(*key).hash();
        }
        u32 i = *pIdx;
        Node* head = m->buckets[i];
        n = m->free;
        n->k = *key;
        m->buckets[i] = n;
        m->free = m->free->next;
        n->next = head;
        m->count++;
    }
    return n;
}
