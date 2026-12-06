#include "common.h"
extern char D_007C2DE0[];
extern "C" void func_001FA490(void*, const void*);
struct RC { s64 n; };
struct SP { void* p; RC* rc; SP(const SP& o) : p(o.p), rc(o.rc) { if (rc) rc->n++; } };
struct T { SP a; SP b; char m[0x40]; u8 f; };
inline void cp(SP* d, const SP& s) { void* p = s.p; RC* r = s.rc; d->p = p; d->rc = r; if (r) r->n++; }
extern "C" T* func_00238260(T* t, SP a, SP b) {
    cp(&t->a, a);
    cp(&t->b, b);
    func_001FA490(t->m, D_007C2DE0);
    t->f = 0;
    return t;
}
