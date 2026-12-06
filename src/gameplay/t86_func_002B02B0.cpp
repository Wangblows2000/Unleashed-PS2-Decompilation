#include "common.h"
struct V2 { f32 x, y; };
struct Val { u32 a; V2 b; Val(const Val& o) : a(o.a), b(o.b) {} };
inline void* operator new(unsigned int, void* p) { return p; }
struct UnkStdio { u32 unk0; u32 unk4; u32 unk8; void* unkC; };
extern "C" UnkStdio* D_0077F760[];
extern "C" void func_0067D008(void* f, const char* s);
extern "C" void func_0067B560();
void* operator new(unsigned int n);
extern "C" char D_007CDAC0[];
extern "C" char D_007CDAE0[];
struct Node { Node* left; Node* right; u32 pc; Val value; };
struct Tree { u32 size; Node* root; Node* pad8; Node* leftmost; };
extern "C" void func_000DDCA0(Node* n, Node* root);
extern "C" Node* RbTree_InsertNode_U32Vec2(Tree* t, Node* parent, bool comp, bool leftmost, const Val& v) {
    if (t->size > 0xFFFFFFFEu) {
        func_0067D008(D_0077F760[0]->unkC, D_007CDAC0);
        func_0067B560();
    }
    Node* n = (Node*)operator new(0x18);
    if (n == 0) {
        func_0067D008(D_0077F760[0]->unkC, D_007CDAE0);
        func_0067B560();
    }
    new (&n->value) Val(v);
    n->right = 0;
    n->left = 0;
    n->pc = (u32)parent | (n->pc & 1);
    if (comp) parent->left = n;
    else parent->right = n;
    t->size++;
    func_000DDCA0(n, t->root);
    if (leftmost) t->leftmost = n;
    return n;
}
/* RbTree_InsertNode_U32Vec2 was func_002B02B0 (address 0x002B02B0); evidence: analysis/naming/names.csv */
