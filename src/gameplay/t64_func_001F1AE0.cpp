#include "common.h"
struct Node { Node* l; Node* r; char pad[0x2C]; f32 key; };
struct Tree { char pad[4]; Node hdr; };
struct Val { char pad[0x24]; f32 key; };
struct Ret { Node* it; u8 ok; Ret(Node* a, const u8& b) : it(a), ok(b) {} };
extern "C" u8 D_008711E4;
extern "C" u8 D_008711E8;
extern "C" Node* func_001F1BA0(Tree* t, Node* y, bool comp, bool left, const Val& v);
extern "C" Ret func_001F1AE0(Tree* t, const Val& v) {
    bool comp = true;
    Node* lo = 0;
    Node* y = &t->hdr;
    Node* x = t->hdr.l;
    bool left = comp;
    while (x != 0) {
        y = x;
        if (v.key < x->key) {
            x = x->l;
            comp = true;
        } else {
            lo = x;
            comp = false;
            x = x->r;
            left = false;
        }
    }
    if (lo == 0 || lo->key < v.key) {
        return Ret(func_001F1BA0(t, y, comp, left, v), D_008711E4);
    }
    return Ret(lo, D_008711E8);
}
