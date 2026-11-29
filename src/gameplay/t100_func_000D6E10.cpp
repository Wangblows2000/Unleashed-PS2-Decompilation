#include "common.h"
struct Item { s32 v; char pad[0x10]; s32 cnt; };
struct It {
    Item** p;
    It(Item** q) : p(q) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return !(*this == o); }
    Item*& operator*() const { return *p; }
    It& operator++() { ++p; return *this; }
};
struct Node {
    s32 pad0;
    f32 x;
    f32 y;
    s32 padC;
    s32 size;
    Item** data;
    Node* child[4];
    It begin() { return It(data); }
    It end() { return It(data + size); }
};
extern "C" const u32 D_007A6860[];
extern "C" s32 func_000D6E10(Node* n, f32* r, s32** out, s32 count) {
    if (n->size != 0) {
        for (It it = n->begin(); it != n->end(); ++it) {
            if ((*it)->cnt <= 0) {
                if (count <= 0) break;
                count--;
                **out = (*it)->v;
                *out += 1;
            }
            (*it)->cnt++;
        }
        return count;
    }
    u32 f = 0;
    if (r[0] >= n->x) f |= 2;
    if (r[2] <= n->x) f |= 1;
    if (r[1] >= n->y) f |= 8;
    if (r[3] <= n->y) f |= 4;
    for (s32 i = 0; i < 4; i++) {
        u32 t = D_007A6860[i];
        if (t == (t & f)) {
            Node* c = n->child[i];
            if (c) count = func_000D6E10(c, r, out, count);
        }
    }
    return count;
}
