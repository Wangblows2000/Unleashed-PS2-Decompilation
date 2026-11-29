#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" char D_007ECC88[];
struct O { void func_0037ADC0(); };
typedef void (O::*PM)();
class C_0084A930 { public: virtual void v0(); C_0084A930() {} };
class C_00855160 : public C_0084A930 {
public:
    PM f; bool b; char pad[7];
    C_00855160(PM g) : f(g), b(true) {}
    virtual void v0();
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct Id { void* p; Id(void* q) : p(q) {} };
extern "C" void func_0010C250(int a, Id id, void* obj);
extern "C" void func_003790D0(int unused, int a) {
    Id id(D_007ECC88);
    func_0010C250(a, id, new C_00855160(&O::func_0037ADC0));
}
