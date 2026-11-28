#include "common.h"
class V { public: virtual ~V() {} };
struct E { int a; V* p; };
struct A { int pad; int n; E* d; };
static inline void dl(V** pp) { if (pp) { delete *pp; } }
extern "C" void func_001F5E50(A* a) {
    E* b = a->d;
    E* e = b + a->n;
    while (b < e) {
        e--;
        if (e) dl(&e->p);
    }
    a->n = 0;
}
