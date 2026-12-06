#include "common.h"
extern "C" u8 D_00850380[];
extern "C" void CSDLIB_RCPtrAbs_Construct(void* p);
extern "C" void CsdmRCPtr_Assign(void* p, const void* o);
struct C { void* vp; s32 x; };
struct Val { u32 a; u32 b; C c; };
struct UnkStdio { u32 unk0; u32 unk4; u32 unk8; void* unkC; };
extern "C" UnkStdio* D_0077F760[];
extern "C" void func_0067D008(void* f, const char* s);
extern "C" void func_0067B560();
void* operator new(unsigned int n);
extern "C" char D_007CB730[];
extern "C" char D_007CB750[];
struct Node { Node* left; Node* right; u32 pc; Val value; };
struct Tree { u32 size; Node* root; Node* pad8; Node* leftmost; };
extern "C" void func_000DDCA0(Node* n, Node* root);
extern "C" Node* RbTree_InsertNode_U64KeyNodePtr(Tree* t, Node* parent, bool comp, bool leftmost, const Val& v) {
    if (t->size > 0xFFFFFFFEu) {
        func_0067D008(D_0077F760[0]->unkC, D_007CB730);
        func_0067B560();
    }
    Node* n = (Node*)operator new(0x1C);
    if (n == 0) {
        func_0067D008(D_0077F760[0]->unkC, D_007CB750);
        func_0067B560();
    }
    Val* pv = &n->value;
    if (pv) {
        pv->a = v.a;
        pv->b = v.b;
        C* pc = &pv->c;
        CSDLIB_RCPtrAbs_Construct(pc);
        pc->vp = D_00850380;
        CsdmRCPtr_Assign(pc, &v.c);
    }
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
/* RbTree_InsertNode_U64KeyNodePtr was func_00288680 (address 0x00288680); evidence: analysis/naming/names.csv */
