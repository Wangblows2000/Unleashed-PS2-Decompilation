// near miss: 13/43, deref temp stack slots swapped; t copy not taken from compare reg
#include "common.h"
struct Val { s32 a; };
struct Node { s32 color; Node* parent; Node* left; Node* right; Val v; };
struct It;
extern "C" void func_001660F0(It* it);
struct It {
    Node* p;
    It(Node* n) : p(n) {}
    Val& operator*() const { return p->v; }
    It& operator--() { func_001660F0(this); return *this; }
    bool operator==(const It& o) const { return p == o.p; }
};
struct RIt {
    It cur;
    RIt(It i) : cur(i) {}
    Val& operator*() const { It t = cur; return *--t; }
    RIt& operator++() { --cur; return *this; }
    Val* operator->() const { return &(operator*()); }
};
inline bool operator!=(const RIt& a, const RIt& b) { return a.cur.p != b.cur.p; }
struct Tree {
    char pad0[0x20];
    s32 size;
    Node header;
    It end() { return It(&header); }
    It begin() { return It(header.left); }
    RIt rbegin() { return RIt(end()); }
    RIt rend() { return RIt(begin()); }
};
extern "C" Val* func_00164740(Tree* t) {
    if (t->size == 0) return 0;
    for (RIt r = t->rbegin(); r != t->rend(); ++r) {
        if (r->a) return r.operator->();
    }
    return 0;
}
