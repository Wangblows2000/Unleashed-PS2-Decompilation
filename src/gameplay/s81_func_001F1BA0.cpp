#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    char pad[0xC];
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
struct Val {
    C_0084A2C0 a;
    C_0084A2C0 b;
    u32 u;
    f32 f;
    Val(const Val& o) : a(o.a), b(o.b), u(o.u), f(o.f) {}
};
inline void* operator new(unsigned int, void* p) { return p; }
struct UnkStdio { u32 unk0; u32 unk4; u32 unk8; void* unkC; };
extern "C" UnkStdio* D_0077F760[];
extern "C" void func_0067D008(void* f, const char* s);
extern "C" void func_0067B560();
void* operator new(unsigned int n);
extern "C" char D_007BF6C0[];
extern "C" char D_007BF6E0[];
struct Node {
    Node* left;
    Node* right;
    u32 pc;
    u32 pad;
    Val value;
};
struct Tree {
    u32 size;
    Node* root;
    Node* leftmost;
};
extern "C" void func_000DDCA0(Node* n, Node* root);
extern "C" Node* func_001F1BA0(Tree* t, Node* parent, bool comp, bool leftmost, const Val& v) {
    if (t->size > 0xFFFFFFFEu) {
        func_0067D008(D_0077F760[0]->unkC, D_007BF6C0);
        func_0067B560();
    }
    Node* n = (Node*)operator new(0x40);
    if (n == 0) {
        func_0067D008(D_0077F760[0]->unkC, D_007BF6E0);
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
