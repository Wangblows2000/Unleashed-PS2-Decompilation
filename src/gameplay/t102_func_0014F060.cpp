#include "common.h"
// Table next (TENTATIVE): looks up the entry after key via func_0014C440, then moves value into key and the found value into val.
class R { public: virtual void v0(); virtual void v1(); int rc; };
union U { f32 f; R* p; };
struct E {
    int flags;
    U u;
    E() { flags = 0x1000001; u.p = 0; }
    ~E() {
        if (flags & 0x8000000) {
            if (--u.p->rc == 0) u.p->v1();
        }
    }
};
extern "C" int func_0014C440(void* a, void* b, E* out);
inline void T102Assign(E* d, const E* s) {
    U old = d->u;
    int of = d->flags;
    d->u.f = s->u.f;
    d->flags = s->flags;
    if (d->flags & 0x8000000) d->u.p->rc++;
    if (of & 0x8000000) {
        if (--old.p->rc == 0) old.p->v1();
    }
}
extern "C" int func_0014F060(void* a, void* b, E* k, E* v) {
    E t;
    if (!func_0014C440(a, b, &t)) return 0;
    T102Assign(k, v);
    T102Assign(v, &t);
    return 1;
}
