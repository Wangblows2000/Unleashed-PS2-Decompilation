#include "common.h"
struct LNode_002A33A0 { LNode_002A33A0* prev; LNode_002A33A0* next; int val; };
struct LIt_002A33A0 {
    LNode_002A33A0* n;
    LIt_002A33A0& operator++() { n = n->next; return *this; }
};
struct TIt_002A33A0 {
    void* n;
    TIt_002A33A0(const TIt_002A33A0& o) : n(o.n) {}
};
struct Tree_002A33A0;
extern "C" TIt_002A33A0 func_002A3430(Tree_002A33A0*);
extern "C" TIt_002A33A0 func_002A3140(Tree_002A33A0*, TIt_002A33A0, const int&);
extern "C" void func_002A33A0(Tree_002A33A0* t, LIt_002A33A0 first, LIt_002A33A0 last) {
    for (; first.n != last.n; ++first) {
        func_002A3140(t, func_002A3430(t), first.n->val);
    }
}
