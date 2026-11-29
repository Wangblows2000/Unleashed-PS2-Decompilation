#include "common.h"
class RB { public: virtual ~RB(); };
class R : public RB { public: u16 f4; s16 cnt; };
struct S { char pad[0x20]; R* a[4]; R* b[4]; R* c[4]; R* d[4]; };
inline void rel(R*& p) {
    R* q = p;
    if (q) {
        if (q->f4) {
            if (--q->cnt == 0) delete q;
        }
        p = 0;
    }
}
extern "C" void func_004CE620(S* s) {
    for (int i = 0; i < 4; i++) {
        rel(s->a[i]);
        rel(s->b[i]);
        rel(s->c[i]);
        rel(s->d[i]);
    }
}
