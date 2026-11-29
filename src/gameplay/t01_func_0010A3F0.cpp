#include "common.h"
struct Node_0010A3F0 { Node_0010A3F0* l; Node_0010A3F0* r; int p; u32 key; };
struct It_0010A3F0 {
    Node_0010A3F0* n;
    It_0010A3F0(Node_0010A3F0* q) : n(q) {}
    It_0010A3F0(const It_0010A3F0& o) : n(o.n) {}
};
struct Tree_0010A3F0 {
    int count;
    Node_0010A3F0 hdr;
    It_0010A3F0 end() { return It_0010A3F0(&hdr); }
    It_0010A3F0 find(const u32& k) {
        Node_0010A3F0* x = hdr.l;
        Node_0010A3F0* y = &hdr;
        while (x) {
            if (!(x->key < k)) { y = x; x = x->l; }
            else x = x->r;
        }
        if (y == &hdr || k < y->key) return end();
        return It_0010A3F0(y);
    }
};
extern "C" void func_0010B2D0(Tree_0010A3F0*, It_0010A3F0);
extern "C" int func_0010A3F0(Tree_0010A3F0* t, const u32& k) {
    It_0010A3F0 i = t->find(k);
    if (i.n == t->end().n) return 0;
    func_0010B2D0(t, i);
    return 1;
}
