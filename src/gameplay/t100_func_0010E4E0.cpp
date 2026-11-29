#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
struct O {
    void func_00111440();
    void func_00111580();
    void func_00111780();
};
typedef void (O::*PM)();
class C_0084A930 {
public:
    C_0084A930() {}
    virtual void v0();
    static void* operator new(u32 n) { return func_000D6BD0(n); }
};
#define HANDLER(V) \
class V : public C_0084A930 { \
public: \
    PM f; \
    u8 flag; \
    char pad[7]; \
    V(PM p, u8 fl) : f(p), flag(fl) {} \
    virtual void v0(); \
};
HANDLER(C_0084AFA0)
HANDLER(C_0084AF90)
HANDLER(C_0084AF80)
struct N { void* p; N(void* q) : p(q) {} };
extern "C" char D_007A9938[];
extern "C" char D_007A9978[];
extern "C" char D_007A99C8[];
extern "C" void func_0010C250(void* reg, N n, C_0084A930* h);
extern "C" void func_0010E4E0(void* self, void* reg) {
    {
        N n(D_007A9938);
        func_0010C250(reg, n, new C_0084AFA0(&O::func_00111440, 0));
    }
    {
        N n(D_007A9978);
        func_0010C250(reg, n, new C_0084AF90(&O::func_00111580, 1));
    }
    {
        N n(D_007A99C8);
        func_0010C250(reg, n, new C_0084AF80(&O::func_00111780, 1));
    }
}
