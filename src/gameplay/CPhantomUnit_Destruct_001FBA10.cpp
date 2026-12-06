#include "common.h"
extern "C" void func_001F25C0(void*, void*);
extern "C" void func_005F4410(void*);
extern "C" void func_005F4340(void*);
extern "C" void func_000D6BF0(void*);
class CD_00201B80 { public: virtual ~CD_00201B80(); };
class R { public: virtual ~R(); u16 h4; s16 h6; };
inline void rel(R* r) {
    if (r->h4) {
        if (--r->h6 == 0) delete r;
    }
}
struct M20 {
    void* p;
    void reset() { if (p) { func_005F4340(p); p = 0; } }
    ~M20() { reset(); }
};
class CPhantomUnit : public CD_00201B80 {
public:
    void* p4;
    char pad8[0x18];
    M20 m20;
    char pad24[0xC];
    R* p30;
    R* p34;
    virtual ~CPhantomUnit();
    void operator delete(void* p) { func_000D6BF0(p); }
};
CPhantomUnit::~CPhantomUnit() {
    if (p4) func_001F25C0(p4, this);
    if (m20.p) {
        func_005F4410(m20.p);
        m20.reset();
    }
    R* r = p34;
    if (r) {
        while (r->h6 > 0) rel(r);
        p34 = 0;
    }
    R* q = p30;
    if (q) {
        rel(q);
        p30 = 0;
    }
}
