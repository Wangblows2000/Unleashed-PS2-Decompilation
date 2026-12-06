#include "common.h"
struct LNode_0010AE70 { LNode_0010AE70* prev; LNode_0010AE70* next; int val; };
struct LIt_0010AE70 {
    LNode_0010AE70* n;
    LIt_0010AE70& operator++() { n = n->next; return *this; }
};
struct TIt_0010AE70 {
    void* n;
    TIt_0010AE70(const TIt_0010AE70& o) : n(o.n) {}
};
struct Tree_0010AE70;
extern "C" TIt_0010AE70 func_0010AF00(Tree_0010AE70*);
extern "C" TIt_0010AE70 List_InsertPtr(Tree_0010AE70*, TIt_0010AE70, const int&);
extern "C" void func_0010AE70(Tree_0010AE70* t, LIt_0010AE70 first, LIt_0010AE70 last) {
    for (; first.n != last.n; ++first) {
        List_InsertPtr(t, func_0010AF00(t), first.n->val);
    }
}
