#include "common.h"
extern "C" char* D_0077F760[];
extern "C" char D_007AD480[];
extern "C" char D_007AD4A0[];
extern "C" void func_0067D008(void* f, const char* s, ...);
extern "C" void func_0067B560();
extern "C" void* func_000D6BD0(u32 n);
struct W { u32 v; W(const W& o) : v(o.v) {} };
struct Val { u32 k; u32 arr[7]; W x; u32 y; };
static inline void* operator new(unsigned int, void* p) { return p; }
struct Node {
    Node* l;
    Node* r;
    u32 pc;
    Val v;
};
extern "C" void func_000DDCA0(Node* n, Node* header);
struct Tree {
    u32 count;
    Node* header;
    u32 f8;
    Node* leftmost;
};
extern "C" Node* RbTree_InsertNode_U32KeyWords(Tree* t, Node* parent, s32 left, s32 lm, const Val* v) {
    if (0xFFFFFFFEu < t->count) {
        func_0067D008(*(void**)(D_0077F760[0] + 0xC), D_007AD480);
        func_0067B560();
    }
    Node* n = (Node*)func_000D6BD0(0x34);
    if (!n) {
        func_0067D008(*(void**)(D_0077F760[0] + 0xC), D_007AD4A0);
        func_0067B560();
    }
    new (&n->v) Val(*v);
    n->r = 0;
    n->l = 0;
    n->pc = (u32)parent | (n->pc & 1);
    if (left) parent->l = n; else parent->r = n;
    t->count++;
    func_000DDCA0(n, t->header);
    if (lm) t->leftmost = n;
    return n;
}
/* RbTree_InsertNode_U32KeyWords was func_00161010 (address 0x00161010); evidence: analysis/naming/names.csv */
