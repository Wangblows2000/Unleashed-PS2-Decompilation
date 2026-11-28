#include "common.h"
struct A { char p[8]; int x; };
class V { public: virtual void v0(); virtual void v1(A*); virtual void v2(); };
extern "C" void func_001EFFC0(V* s, A* a) {
    if (a->x) {
        s->v2();
        s->v1(a);
    }
}
