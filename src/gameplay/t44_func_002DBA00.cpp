#include "common.h"
struct E { char b[0xF0]; };
struct It {
    E* p;
    It(E* q) : p(q) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return !(*this == o); }
    It& operator++() { ++p; return *this; }
};
struct V { char pad[0x18]; int n; E* d;
    It begin() { return It(d); }
    It end() { return It(d + n); }
};
extern "C" void func_002DBCE0(It);
extern "C" void func_002DBA00(V* s) {
    for (It it = s->begin(); it != s->end(); ++it) func_002DBCE0(it);
}
