#include "common.h"
extern "C" {
void* func_000D6BD0(unsigned n);
void func_000D6BF0(void* p);
void func_0067D008(int a, void* b);
void func_0067B560();
struct Q { char pad[0xC]; int f; };
extern Q* D_0077F760[];
extern char D_007C7340[];
}
inline void* operator new(unsigned, void* p) { return p; }
struct SP { int a; long* rc; SP(const SP& o) : a(o.a), rc(o.rc) { if (rc) ++*rc; } };
struct V { char name[0x30]; SP sp; };
struct N { N* A; N* B; V v; };
struct Lst { int cnt; char* head; };
struct G {
    char* list; N* node;
    G(char* l, N* n) : list(l), node(n) {}
    ~G() { if (node) func_000D6BF0(node); }
} __attribute__((aligned(16)));
extern "C" int func_0023A150(N** out, Lst* l, N*** pos, V* val) {
    char* s1 = (char*)l + 4;
    N* n = (N*)func_000D6BD0(0x40);
    if (!n) { func_0067D008(D_0077F760[0]->f, D_007C7340); func_0067B560(); }
    G g(s1, n);
    new (&n->v) V(*val);
    N* q = g.node;
    N* p = (N*)*pos;
    N* r = p->A;
    g.node = 0;
    r->B = q;
    q->A = p->A;
    p->A = q;
    q->B = p;
    l->cnt++;
    *out = q;
    return 0;
}
