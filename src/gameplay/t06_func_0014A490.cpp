#include "common.h"
class UnkVirt_0014A490 { public: virtual void v0(); virtual void v1(); s32 ref; };
union U { f32 f; UnkVirt_0014A490* p; };
struct Val {
    u32 type; U u;
    void set(const Val& v) {
        u32 ot = type;
        U ou = u;
        u = v.u;
        type = v.type;
        if (type & 0x8000000) u.p->ref++;
        if (ot & 0x8000000) {
            if (--ou.p->ref == 0) ou.p->v1();
        }
    }
};
struct Node { Val val; s32 unk8; Node* next; };
struct Tbl { s32 unk0; s32 count; s32 unk8; Node* free; Node** buckets; };
extern "C" Node* func_0014A490(Tbl* o, s32 idx, const Val& v) {
    Node* head = o->buckets[idx];
    Node* n = o->free;
    n->val.set(v);
    o->buckets[idx] = n;
    o->free = o->free->next;
    n->next = head;
    o->count++;
    return n;
}
