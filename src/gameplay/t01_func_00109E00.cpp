#include "common.h"
struct Node_00109E00 { char pad[0x10]; void* v; };
struct It_00109E00 {
    Node_00109E00* n;
    It_00109E00(Node_00109E00* q) : n(q) {}
    bool operator!=(It_00109E00 o) { return n != o.n; }
};
extern "C" void func_000FEA60(It_00109E00*);
extern "C" int func_0010BBE0(void*);
extern "C" void func_0010C0E0(void*, f32);
struct Tree_00109E00 {
    int count;
    char hdr[8];
    Node_00109E00* left;
    It_00109E00 begin() { return It_00109E00(left); }
    It_00109E00 end() { return It_00109E00((Node_00109E00*)hdr); }
};
extern "C" void func_00109E00(Tree_00109E00* t, f32 x) {
    if (t->count == 0) return;
    It_00109E00 e = t->end();
    for (It_00109E00 i = t->begin(); i.n != e.n; func_000FEA60(&i)) {
        if (!func_0010BBE0(i.n->v)) func_0010C0E0(i.n->v, x);
    }
}
