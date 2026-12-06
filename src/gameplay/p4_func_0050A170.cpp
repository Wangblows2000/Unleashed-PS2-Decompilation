#include "common.h"
struct Val { char b[0x28]; };
extern "C" void* func_0010B540(u32 n, void* p);
extern "C" Val* CSwapTexList_Construct2(void* p, const Val* v);
struct Node { Node* prev; Node* next; Val val; };
struct It { Node* p; };
struct List { s32 count; };
struct FileLike { char pad[0xC]; void* fC; };
extern FileLike* D_0077F760[];
extern char D_00815D50[];
extern "C" void* func_000D6BD0(u32 n);
extern "C" void func_000D6BF0(void* p);
extern "C" void func_0067D008(void* f, const char* s);
extern "C" void func_0067B560();
struct Holder {
    void* a; Node* n; s32 pad8;
    Holder(void* a_, Node* n_) : a(a_), n(n_) {}
    ~Holder() { if (n) func_000D6BF0(n); }
    Node* release() { Node* r = n; n = 0; return r; }
};
static inline Node* link(Node* p, Node* n) { p->prev->next = n; n->prev = p->prev; p->prev = n; n->next = p; return n; }
extern "C" int func_0050A170(It* out, List* l, It* pos, const Val* v) {
    void* a = (char*)l + 4;
    Node* n = (Node*)func_000D6BD0(0x30);
    if (!n) {
        func_0067D008(D_0077F760[0]->fC, D_00815D50);
        func_0067B560();
    }
    Holder h(a, n);
    void* p = func_0010B540(0x28, &n->val);
    if (p) CSwapTexList_Construct2(p, v);
    Node* nn = link(pos->p, h.release());
    l->count++;
    out->p = nn;
    return 0;
}
