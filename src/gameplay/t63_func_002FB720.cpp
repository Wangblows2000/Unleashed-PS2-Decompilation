#include "common.h"
extern "C" int func_001659E0(void* a, void* key);
struct E { char* p; int b; };
struct It {
    E* p;
    It(E* q) : p(q) {}
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return !(*this == o); }
    It& operator++() { p++; return *this; }
    E& operator*() const { return *p; }
};
struct V { char pad[0x10]; int n; E* d; It begin() { return It(d); } It end() { return It(d + n); } };
extern "C" int func_002FB720(V* v, void* key) {
    int i = 0;
    for (It it = v->begin(); it != v->end(); ++it) {
        if (func_001659E0((*it).p + 0x10, key)) return i;
        i++;
    }
    return -1;
}
