#include "common.h"
class B { public: virtual ~B() {} };
class O : public B { public: u16 f; s16 rc; };
struct T { char p0[0x20]; O* c[17]; O* b[17]; O* a[17]; };
static inline void rel(O*& r) {
    O* o = r;
    if (o) {
        if (o->f) {
            if (--o->rc == 0) delete o;
        }
        r = 0;
    }
}
extern "C" void func_00424FC0(T* self) {
    for (int i = 0; i < 17; i++) {
        rel(self->a[i]);
        rel(self->b[i]);
        rel(self->c[i]);
    }
}
