#include "common.h"
struct N { char pad[0x10]; char* v; };
struct It {
    N* p;
    It(N* q) : p(q) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return p != o.p; }
};
extern "C" void func_000FEA60(It*);
extern "C" void func_002D6730(void*);
extern "C" void func_002D6240(char* s) {
    It it(*(N**)(s + 0xC));
    It e((N*)(s + 4));
    for (; it != e; func_000FEA60(&it)) {
        char* x = it.p->v;
        if (x) *(u16*)(x + 4) |= 1;
    }
    func_002D6730(s);
}
