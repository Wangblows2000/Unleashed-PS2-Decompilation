#include "common.h"
inline void* operator new(unsigned int, void* p) { return p; }
struct A { int w[4]; };
struct C { char c[16]; };
struct Val { int a, b, c, d; C s; Val(const Val& o) : a(o.a), b(o.b), c(o.c), d(o.d), s(o.s) {} };
struct Node { Node* next; Node* prev; Val v; };
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void func_000D6BF0(void*);
extern "C" void func_0067D008(void*, const char*);
extern "C" void func_0067B560();
extern "C" char* D_0077F760[];
extern "C" char D_00815C60[];
struct Holder {
    void* a; Node* p; char pad[8];
    Holder(void* a_, Node* p_) : a(a_), p(p_) {}
    ~Holder() { if (p) func_000D6BF0(p); }
    Node* release() { Node* r = p; p = 0; return r; }
};
struct Lst { int count; int alloc; };
extern "C" int func_00504870(Node** out, Lst* l, Node** pos, const Val* v) {
    int* al = &l->alloc;
    Node* n = (Node*)func_000D6BD0(0x28);
    if (!n) {
        func_0067D008(*(void**)(D_0077F760[0] + 0xC), D_00815C60);
        func_0067B560();
    }
    Holder h(al, n);
    new (&n->v) Val(*v);
    Node* r = h.release();
    Node* p = *pos;
    p->next->prev = r;
    r->next = p->next;
    p->next = r;
    r->prev = p;
    l->count++;
    *out = r;
    return 0;
}
