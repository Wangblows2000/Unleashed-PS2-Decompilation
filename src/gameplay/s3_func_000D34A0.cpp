#include "common.h"
class V { public: char p[0xC]; int k; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); };
extern "C" void func_000D34A0(V* s) {
    if (s->k == 1) s->v3();
    else if (s->k == 2) s->v2();
}
