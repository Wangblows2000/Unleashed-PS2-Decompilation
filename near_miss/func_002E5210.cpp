// near miss: 27/33, a0 copied to s1 before first null test
#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void func_002E7190(void*, void*);

struct M_002E5210 {
    int pad;
    void* p;
    ~M_002E5210() {
        if (this) {
            if (p) {
                func_002E7190(this, p);
            }
        }
    }
};
struct R_002E5210 {
    int pad;
    M_002E5210 m;
    void operator delete(void* x) { func_000D6BF0(x); }
};
struct B_002E5210 {};
struct Q_002E5210 : public B_002E5210 {
    R_002E5210* r;
    ~Q_002E5210() { delete r; }
    void operator delete(void* x) { func_000D6BF0(x); }
};

static inline void dq(Q_002E5210*& p) { delete p; } struct H_002E5210 { Q_002E5210* q; H_002E5210(Q_002E5210* x) : q(x) {} ~H_002E5210() { delete q; } }; extern "C" int func_002E5210(Q_002E5210* q) {
    if (q) {
        delete q;
    }
    return 0;
}
