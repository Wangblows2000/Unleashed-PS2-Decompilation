#include "common.h"
struct CB {
    long use_count_;
    long weak_count_;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
};
struct SC { CB* pi; };
struct H { void* px; SC pn; };
class R { public: virtual ~R(); u16 h4; s16 rc; };
struct S { char pad[0x110]; R* r; H* h; };
extern "C" void func_000D6BF0(void* p);
static inline void rel(CB* pi) {
    if (--pi->use_count_ == 0) {
        pi->dispose();
        if (--pi->weak_count_ == 0) pi->destroy();
    }
}
static inline void scd(SC* sc) { if (sc) { if (sc->pi) rel(sc->pi); } }
static inline void hd(H* h) { if (h) { scd(&h->pn); } }
static inline void dd(H* h) { if (h) { hd(h); func_000D6BF0(h); } }
extern "C" void func_002BD660(S* s) {
    H* h = s->h;
    if (h) {
        dd(h);
        s->h = 0;
    }
    R* r = s->r;
    if (r) {
        if (r->h4 != 0) {
            if (--r->rc == 0) delete r;
        }
        s->r = 0;
    }
}
