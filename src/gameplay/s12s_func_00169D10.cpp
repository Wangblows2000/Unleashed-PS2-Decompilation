#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
struct O {
    void func_0016B490(); void func_0016B4A0(); void func_0016C0E0(); void func_0016B4B0(); void func_0016B4C0(); void func_0016C170(); void func_0016C1C0(); void func_0016C1D0(); void func_0016C1E0(); void func_0016C1F0();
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
DERIVED(C_0084B610)
DERIVED(C_0084B600)
DERIVED(C_0084B5F0)
DERIVED(C_0084B5E0)
DERIVED(C_0084B5D0)
DERIVED(C_0084B5C0)
DERIVED(C_0084B5B0)
DERIVED(C_0084B5A0)
DERIVED(C_0084B590)
DERIVED(C_0084B580)
struct Key { void* p; Key(void* q) : p(q) {} };
extern "C" char D_007AD858[], D_007AD898[], D_007A7458[], D_007AD8D8[], D_007AD928[], D_007AD978[], D_007A7738[], D_007A77E8[], D_007AD9B8[], D_007AD9F8[];
extern "C" void func_0010C250(void* r, Key k, C_0084A930* h);
extern "C" void func_00169D10(void* self, void* r) {
    { Key k(D_007AD858); func_0010C250(r, k, new C_0084B610(&O::func_0016B490)); }
    { Key k(D_007AD898); func_0010C250(r, k, new C_0084B600(&O::func_0016B4A0)); }
    { Key k(D_007A7458); func_0010C250(r, k, new C_0084B5F0(&O::func_0016C0E0)); }
    { Key k(D_007AD8D8); func_0010C250(r, k, new C_0084B5E0(&O::func_0016B4B0)); }
    { Key k(D_007AD928); func_0010C250(r, k, new C_0084B5D0(&O::func_0016B4C0)); }
    { Key k(D_007AD978); func_0010C250(r, k, new C_0084B5C0(&O::func_0016C170)); }
    { Key k(D_007A7738); func_0010C250(r, k, new C_0084B5B0(&O::func_0016C1C0)); }
    { Key k(D_007A77E8); func_0010C250(r, k, new C_0084B5A0(&O::func_0016C1D0)); }
    { Key k(D_007AD9B8); func_0010C250(r, k, new C_0084B590(&O::func_0016C1E0)); }
    { Key k(D_007AD9F8); func_0010C250(r, k, new C_0084B580(&O::func_0016C1F0)); }
}
