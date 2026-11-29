#include "common.h"
struct Node { Node* l; Node* r; char pad[8]; u32 key; };
struct Tree { char pad[4]; Node hdr; };
struct Ret { Node* it; u8 ok; Ret(Node* a, const u8& b) : it(a), ok(b) {} };
extern "C" u8 D_008711D0;
extern "C" u8 D_008711D4;
extern "C" Node* func_001EBD80(Tree* t, Node* y, bool comp, bool left, const u32& k);
extern "C" Ret func_001EA400(Tree* t, const u32& k) {
    bool comp = true;
    Node* lo = 0;
    Node* y = &t->hdr;
    Node* x = t->hdr.l;
    bool left = comp;
    while (x != 0) {
        y = x;
        if (k < x->key) {
            x = x->l;
            comp = true;
        } else {
            lo = x;
            comp = false;
            x = x->r;
            left = false;
        }
    }
    if (lo == 0 || lo->key < k) {
        return Ret(func_001EBD80(t, y, comp, left, k), D_008711D0);
    }
    return Ret(lo, D_008711D4);
}
