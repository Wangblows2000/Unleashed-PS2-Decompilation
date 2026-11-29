#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
struct O {
    void func_00300870(); void func_00300880(); void func_00300890();
    void func_003008A0(); void func_003008B0(); void func_003008C0();
};
typedef void (O::*PM)();
class C_0084A930 {
public:
    C_0084A930() {}
    virtual void v0();
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
#define DERIVED(N) \
class N : public C_0084A930 { \
public: \
    PM pm; u8 on; char pad[7]; \
    N(PM p) : pm(p), on(1) {} \
    virtual void v0(); \
};
DERIVED(C_00853F00)
DERIVED(C_00853EF0)
DERIVED(C_00853EE0)
DERIVED(C_00853ED0)
DERIVED(C_00853EC0)
DERIVED(C_00853EB0)
struct Key { void* p; Key(void* q) : p(q) {} };
extern "C" char D_007B6DD8[], D_007B6D28[], D_007B3D68[], D_007B3CC8[], D_007C4888[], D_007CCAB8[];
extern "C" void func_0010C250(void* r, Key k, C_0084A930* h);
extern "C" void func_00300560(void* self, void* r) {
    { Key k(D_007B6DD8); func_0010C250(r, k, new C_00853F00(&O::func_00300870)); }
    { Key k(D_007B6D28); func_0010C250(r, k, new C_00853EF0(&O::func_00300880)); }
    { Key k(D_007B3D68); func_0010C250(r, k, new C_00853EE0(&O::func_00300890)); }
    { Key k(D_007B3CC8); func_0010C250(r, k, new C_00853ED0(&O::func_003008A0)); }
    { Key k(D_007C4888); func_0010C250(r, k, new C_00853EC0(&O::func_003008B0)); }
    { Key k(D_007CCAB8); func_0010C250(r, k, new C_00853EB0(&O::func_003008C0)); }
}
