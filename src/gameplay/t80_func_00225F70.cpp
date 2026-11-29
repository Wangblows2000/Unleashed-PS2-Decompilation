#include "common.h"
struct V { s32 a, b, c, d; V(const V& o) : a(o.a), b(o.b), c(o.c), d(o.d) {} };
struct Node { Node* prev; Node* next; V val; };
struct It { Node* p; };
struct List { s32 count; };
struct FileLike { char pad[0xC]; void* fC; };
extern FileLike* D_0077F760[];
extern char D_007C5D60[];
extern "C" void* func_000D6BD0(u32 n);
extern "C" void func_000D6BF0(void* p);
extern "C" void func_0067D008(void* f, const char* s);
extern "C" void func_0067B560();
inline void* operator new(unsigned int, void* p) { return p; }
struct Holder {
    void* a; Node* n; s32 pad8;
    Holder(void* a_, Node* n_) : a(a_), n(n_) {}
    ~Holder() { if (n) func_000D6BF0(n); }
    Node* release() { Node* r = n; n = 0; return r; }
};
static inline Node* link(Node* p, Node* n) { p->prev->next = n; n->prev = p->prev; p->prev = n; n->next = p; return n; }
extern "C" int func_00225F70(It* out, List* l, It* pos, const V* v) {
    void* a = (char*)l + 4;
    Node* n = (Node*)func_000D6BD0(0x18);
    if (!n) {
        func_0067D008(D_0077F760[0]->fC, D_007C5D60);
        func_0067B560();
    }
    Holder h(a, n);
    new (&n->val) V(*v);
    Node* nn = link(pos->p, h.release());
    l->count++;
    out->p = nn;
    return 0;
}
