#include "common.h"
class C { public: virtual void v0(); virtual void v1(); virtual int v2(); virtual int v3(); virtual void v4(); virtual void v5(int, int); };
extern "C" int func_00159890(C* c) {
    int a = c->v3();
    c->v5(0, 1);
    int b = c->v3();
    c->v5(a, 2);
    return b;
}
