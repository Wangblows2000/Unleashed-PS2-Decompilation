#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    char pad[0xC];
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
struct A { u32 x0; char p0[0xC]; A(const A& o) : x0(o.x0) {} };
struct B { u32 u10; char p1[0xC]; C_0084A2C0 v; u32 u30; u32 u34; u8 b38; B(const B& o) : u10(o.u10), v(o.v), u30(o.u30), u34(o.u34), b38(o.b38) {} };
struct Val { A a; B b; Val(const Val& o) : a(o.a), b(o.b) {} };
inline void* operator new(unsigned int, void* p) { return p; }
struct UnkStdio { u32 unk0; u32 unk4; u32 unk8; void* unkC; };
extern "C" UnkStdio* D_0077F760[];
extern "C" void func_0067D008(void* f, const char* s);
extern "C" void func_0067B560();
void* operator new(unsigned int n);
extern "C" char D_007BE5A0[];
extern "C" char D_007BE660[];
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
    Node* pad8;
    Node* leftmost;
};
extern "C" void func_000DDCA0(Node* n, Node* root);
extern "C" Node* func_001EBD80(Tree* t, Node* parent, bool comp, bool leftmost, const Val& v) {
    if (t->size > 0xFFFFFFFEu) {
        func_0067D008(D_0077F760[0]->unkC, D_007BE5A0);
        func_0067B560();
    }
    Node* n = (Node*)operator new(0x50);
    if (n == 0) {
        func_0067D008(D_0077F760[0]->unkC, D_007BE660);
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
