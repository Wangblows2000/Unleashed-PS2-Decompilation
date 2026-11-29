#include "common.h"
struct Val { s32 pad0; s32 pad4; s32 key; char padC[0x14 - 0xC]; s32 x14; char pad18[0x24 - 0x18]; s32 x24; };
struct Node { Node* prev; Node* next; Val v; };
struct Hdr { Node* prev; Node* next; };
struct Self { s32 pad0; s32 pad4; s32 n8; s32 cur; s32 curb; s32 n14; Hdr hdr; };
struct It {
    Node* p;
    It(Node* n) : p(n) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return p != o.p; }
};
extern "C" void func_00509C50(Val* v, s32 a);
extern "C" void func_00509D80(Val* v, s32 b);
extern "C" s32 func_0051EDE0(s32 a);
extern "C" s32 func_00509500(Self* self, s32* pkey, s32 b) {
    s32 r;
    s32 key = *pkey;
    if (key == 0) {
        r = -1;
    } else if (self->n14 == 0) {
        r = -1;
    } else if (self->cur != key || self->curb != b) {
        It end((Node*)&self->hdr);
        It it(self->hdr.next);
        for (; it != end; it = It(it.p->next)) {
            if (key == it.p->v.key) break;
        }
        self->cur = key;
        self->curb = b;
        if (it.p->v.x24 == 0) func_00509C50(&it.p->v, self->n8);
        func_00509D80(&it.p->v, b);
        r = func_0051EDE0(it.p->v.x14);
    } else {
        r = 1;
    }
    return r;
}
