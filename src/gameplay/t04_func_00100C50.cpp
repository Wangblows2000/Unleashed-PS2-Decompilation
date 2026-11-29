#include "common.h"
struct P;
extern "C" void func_000D6BF0(void*);
struct It {
    P** p;
    It(P** q) : p(q) {}
    P*& operator*() const { return *p; }
    It& operator++() { ++p; return *this; }
    bool operator<(const It& o) const { return p < o.p; }
};
struct ArrBase { s32 cap; s32 n; P** data; ~ArrBase() { if (data) func_000D6BF0(data); } };
struct Arr1 : ArrBase { ~Arr1() {} };
struct Arr : Arr1 { ~Arr() {} };
class C_0084ADE0 {
public:
    Arr a;
    virtual ~C_0084ADE0();
    virtual void v1();
    virtual void v2(P*);
    It begin() { return It(a.data); }
    It end() { return It(a.data + a.n); }
    void operator delete(void* p) { func_000D6BF0(p); }
};
C_0084ADE0::~C_0084ADE0() {
    for (It it = begin(); it < end(); ++it) {
        if (*it) v2(*it);
    }
    a.n = 0;
}
