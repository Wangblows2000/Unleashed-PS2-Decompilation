#include "common.h"
extern "C" void func_000D6BF0(void*);
class SCB {
public:
    long use;
    long weak;
    virtual ~SCB();
    virtual void dispose();
    virtual void destroy();
    void weak_release() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weak_release(); } }
};
struct SC { SCB* pi; };
inline void sc_del(SC* c) { if (c) { SCB* pi = c->pi; if (pi) pi->release(); } }
struct SP { void* px; SC pn; };
inline void sp_del(SP* s) { if (s) sc_del(&s->pn); }
struct T { s32 a; SP sp; };
inline void t_del(T* p) { if (p) { sp_del(&p->sp); func_000D6BF0(p); } }
struct Node { Node* prev; Node* next; T* val; };
struct It {
    Node* n;
    It(Node* p) : n(p) {}
    It(const It& o) : n(o.n) {}
    bool operator==(const It& o) const { return n == o.n; }
    bool operator!=(const It& o) const { return n != o.n; }
    void operator++() { n = n->next; }
    T*& operator*() const { return n->val; }
};
struct List {
    s32 size;
    Node sent;
    It begin() { return It(sent.next); }
    It end() { return It(&sent); }
};
extern "C" List D_00880170;
extern "C" u8 D_00872E68;
extern "C" It func_00109B10(List*, It, It);
extern "C" void func_001972B0(void) {
    if (D_00872E68) {
        if (D_00880170.size != 0) {
            It it = D_00880170.begin();
            It e = D_00880170.end();
            for (; it != e; ++it) {
                T* p = *it;
                if (p) { t_del(p); *it = 0; }
            }
        }
        func_00109B10(&D_00880170, D_00880170.begin(), D_00880170.end());
    }
    D_00872E68 = 0;
}
