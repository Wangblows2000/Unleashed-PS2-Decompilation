#include "common.h"
struct E { int key; char pad[0x2C]; };
struct It {
    E* p;
    It(E* q) : p(q) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(E* o) const { return !(p == o); }
    E* operator->() const { return p; }
    It& operator++() { ++p; return *this; }
};
struct S {
    char pad[0xB4];
    int n;
    E* d;
    It begin() { return It(d); }
    It end() { return It(d + n); }
};
extern "C" int func_0020C030(S* s, int key) {
    if (key == 0) return 0;
    E* e = s->d + s->n;
    for (It it = s->begin(); it != e; ++it) {
        if (it->key == key) return 0;
    }
    return 1;
}
