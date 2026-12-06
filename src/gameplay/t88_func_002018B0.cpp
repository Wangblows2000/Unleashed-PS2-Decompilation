#include "common.h"
struct G { char pad[0xC]; s32 c; };
extern G* D_0077F760[];
extern char D_007C32D0[];
extern char D_007C32F0[];
extern "C" void func_0067D008(s32 a, const char* s);
extern "C" void func_0067B560();
extern "C" void* func_000D6BD0(u32 n);
struct SCB { long use_count_; };
struct SC { SCB* pi_; SC(const SC& r) : pi_(r.pi_) { if (pi_ != 0) ++pi_->use_count_; } };
struct SP { void* px; SC pn; };
struct V { s32 key; SP sp; };
struct Node { Node* left; Node* right; u32 parent; V v; };
struct Tree { u32 count; void* header; char pad[4]; Node* xC; };
inline void* operator new(unsigned int, void* p) { return p; }
extern "C" void func_000DDCA0(Node* n, void* h);
extern "C" Node* RbTree_InsertNode_S32KeySharedPtr_2(Tree* t, Node* pos, s32 left, s32 setx, const V* val) {
    if (t->count > 0xFFFFFFFE) {
        func_0067D008(D_0077F760[0]->c, D_007C32D0);
        func_0067B560();
    }
    Node* n = (Node*)func_000D6BD0(sizeof(Node));
    if (!n) {
        func_0067D008(D_0077F760[0]->c, D_007C32F0);
        func_0067B560();
    }
    new (&n->v) V(*val);
    n->right = 0;
    n->left = 0;
    n->parent = (u32)pos | (n->parent & 1);
    if (left) pos->left = n; else pos->right = n;
    t->count++;
    func_000DDCA0(n, t->header);
    if (setx) t->xC = n;
    return n;
}
/* RbTree_InsertNode_S32KeySharedPtr_2 was func_002018B0 (address 0x002018B0); evidence: analysis/naming/names.csv */
