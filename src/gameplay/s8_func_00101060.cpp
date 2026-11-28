#include "common.h"
extern "C" void func_0051F120(void*);
extern "C" void func_001084F0(void*);
extern "C" void func_000D6BF0(void*);
struct X { int a; void* b; };
struct CD_000D2760 { char pad[0xC]; X* x; char pad2[8]; ~CD_000D2760(); };
struct C_0084AE00 {
    CD_000D2760 m;
    virtual ~C_0084AE00();
    void operator delete(void* p) { func_000D6BF0(p); }
};
C_0084AE00::~C_0084AE00() {
    if (m.x) {
        func_0051F120(m.x->b);
        func_001084F0(m.x);
    }
}
