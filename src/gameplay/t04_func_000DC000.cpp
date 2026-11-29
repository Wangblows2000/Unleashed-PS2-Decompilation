#include "common.h"
struct El { u8 flags; char p[3]; void* f4; void* f8; };
struct It {
    El* p;
    It(El* q) : p(q) {}
    El* operator->() const { return p; }
    It& operator++() { ++p; return *this; }
    bool operator<(const It& o) const { return p < o.p; }
};
struct V {
    char pad[4]; s32 n; El* data;
    It begin() { return It(data); }
    It end() { return It(data + n); }
};
extern "C" void func_000D6700(void*);
extern "C" void func_000DC630(V*);
extern "C" void func_000DC000(V* v) {
    for (It it = v->begin(); it < v->end(); ++it) {
        if (it->f4) func_000D6700(it->f4);
        if (it->flags & 1) {
            if (it->f8) func_000D6700(it->f8);
        }
    }
    func_000DC630(v);
}
