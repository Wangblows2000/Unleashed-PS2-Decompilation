#include "common.h"
// Red-black tree "insert node at" (MSL __tree, TENTATIVE; same shape as family w12_msl_tree_insert_node_v4)
// for an 8-byte value {u32, f32}: size check, node = operator new(0x14), placement copy at +0xC, link,
// ++size, rebalance func_000DDCA0, leftmost update.
inline void* operator new(unsigned int, void* p) { return p; }
struct T85V8 { u32 a; f32 b; T85V8(const T85V8& o) : a(o.a), b(o.b) {} };
struct T85Node {
    T85Node* left;
    T85Node* right;
    u32 parent_color;
    T85V8 v;
};
struct T85Tree {
    u32 size;
    T85Node header;
};
struct T85Reent { u32 unk0[3]; void* err; };
extern "C" T85Reent* D_0077F760[];
extern "C" s32 func_0067D008(void* f, const char* fmt, ...);
extern "C" void func_0067B560(void);
extern "C" char D_007AD3F0[];
extern "C" char D_007AD410[];
extern "C" void* func_000D6BD0(u32 n);
extern "C" void func_000DDCA0(T85Node* n, T85Node* root);
extern "C" T85Node* RbTree_InsertNode_U32F32(T85Tree* t, T85Node* parent, bool comp, bool leftmost, const T85V8& v) {
    if (t->size > 0xFFFFFFFEu) {
        func_0067D008(D_0077F760[0]->err, D_007AD3F0);
        func_0067B560();
    }
    T85Node* n = (T85Node*)func_000D6BD0(sizeof(T85Node));
    if (n == 0) {
        func_0067D008(D_0077F760[0]->err, D_007AD410);
        func_0067B560();
    }
    new (&n->v) T85V8(v);
    n->right = 0;
    n->left = 0;
    n->parent_color = (u32)parent | (n->parent_color & 1);
    if (comp) parent->left = n;
    else parent->right = n;
    t->size++;
    func_000DDCA0(n, t->header.left);
    if (leftmost) *(void**)((u8*)t + 0xC) = n;
    return n;
}
/* RbTree_InsertNode_U32F32 was func_001606C0 (address 0x001606C0); evidence: analysis/naming/names.csv */
