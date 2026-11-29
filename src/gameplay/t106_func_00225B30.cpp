#include "common.h"
class UnkVirt_00225B30 { public: virtual ~UnkVirt_00225B30(); };
class UnkRef_00225B30 { public: virtual ~UnkRef_00225B30(); u16 mem; s16 ref; };
struct N22 { N22* prev; N22* next; void* data; };
struct It22 {
    N22* p;
    It22(N22* n) : p(n) {}
    It22(const It22& o) : p(o.p) {}
    bool operator==(const It22& o) const { return p == o.p; }
    bool operator!=(const It22& o) const { return p != o.p; }
    It22& operator++() { p = p->next; return *this; }
};
struct L22 { s32 a; N22* prev; N22* next; };
struct M22 { s32 a; void* p; };
struct O22 { s32 a; M22 m; };
struct T225B30 {
    L22 la;
    L22 lb;
    L22 lc;
    O22* p24;
    s32 w28;
    s32 w2C;
    s32 w30;
};
extern "C" void func_001F25C0(void*, void*);
extern "C" It22 func_00109B10(L22*, It22, It22);
extern "C" It22 func_00225E10(L22*, It22, It22);
extern "C" void func_00201420(M22*, void*);
extern "C" void func_000D6BF0(void*);
static inline void mdt(M22* m) { if (m) { if (m->p) func_00201420(m, m->p); } }
static inline void mdt2(M22* m) { if (m) mdt(m); }
static inline void dd(O22* t) { if (t) { mdt2(&t->m); func_000D6BF0(t); } }
extern "C" void func_00225B30(T225B30* s, void* arg) {
    {
        N22* end = (N22*)&s->la.prev;
        for (It22 it(s->la.next); it.p != end; ++it) {
            func_001F25C0(arg, it.p->data);
            delete (UnkVirt_00225B30*)it.p->data;
        }
    }
    {
        N22* end = (N22*)&s->lc.prev;
        for (It22 it(s->lc.next); it.p != end; ++it) {
            UnkRef_00225B30* r = (UnkRef_00225B30*)it.p->data;
            if (r->mem != 0) {
                if (--r->ref == 0) delete r;
            }
        }
    }
    func_00109B10(&s->la, It22(s->la.next), It22((N22*)&s->la.prev));
    func_00225E10(&s->lb, It22(s->lb.next), It22((N22*)&s->lb.prev));
    func_00109B10(&s->lc, It22(s->lc.next), It22((N22*)&s->lc.prev));
    s->w2C = 0;
    s->w30 = 0;
    s->w28 = 8;
    if (s->p24) {
        dd(s->p24);
        s->p24 = 0;
    }
}
