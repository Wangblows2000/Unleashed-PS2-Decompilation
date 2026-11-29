#include "common.h"
class UnkVirt_002D6380 { public: char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(int);
};
struct N { char pad[0x10]; UnkVirt_002D6380* v; };
struct It {
    N* p;
    It(N* q) : p(q) {}
    bool operator!=(const It& o) const { return p != o.p; }
};
extern "C" void func_000FEA60(It*);
extern "C" void func_002D6380(char* s, int a) {
    if (*(int*)(s + 0x10) == 0) return;
    It it(*(N**)(s + 0xC));
    It e((N*)(s + 4));
    for (; it != e; func_000FEA60(&it)) {
        UnkVirt_002D6380* x = it.p->v;
        if (x) x->v13(a);
    }
}
