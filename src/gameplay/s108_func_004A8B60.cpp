#include "common.h"
class R { public: virtual ~R(); u16 a; s16 b; };
struct S { char p[0x1A8]; R* r0; R* r1; int h; };
extern "C" void func_0023AF60(void*, int);
extern "C" void func_004A8B60(S* s) {
    func_0023AF60(s, s->h);
    R* p = s->r0;
    if (p->a) {
        if (--p->b == 0) delete p;
    }
    s->r0 = 0;
    R* q = s->r1;
    if (q->a) {
        if (--q->b == 0) delete q;
    }
    s->r1 = 0;
}
