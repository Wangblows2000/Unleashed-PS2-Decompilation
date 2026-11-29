#include "common.h"
struct P { char pad[0x20]; s32 f20; };
struct It {
    P** p;
    It(P** q) : p(q) {}
    P*& operator*() const { return *p; }
    It& operator++() { ++p; return *this; }
    bool operator==(const It& o) const { return p == o.p; }
    bool operator!=(const It& o) const { return !(*this == o); }
};
class Vec {
public:
    char pad[4]; s32 n; P** data;
    virtual void v0(); virtual void v1(); virtual void v2(P*);
    It begin() { return It(data); }
    It end() { return It(data + n); }
};
extern "C" P** func_001007B0(Vec*, P**);
extern "C" void func_000FF400(Vec* self) {
    for (It it = self->begin(); it != self->end(); ++it) {
        P* p = *it;
        if (p && p->f20) {
            self->v2(p);
            it = It(func_001007B0(self, it.p) - 1);
        }
    }
}
