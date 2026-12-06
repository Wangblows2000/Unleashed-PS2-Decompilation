#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" char D_007ECC88[];
struct O { void func_0037ADC0(); };
typedef void (O::*PM)();
class CMessageProcess_MessageCallBase { public: virtual void v0(); CMessageProcess_MessageCallBase() {} };
class CMessageProcess_CMessageCallImp_CEntrance_Message_MsgPlayerHaveDisappeared : public CMessageProcess_MessageCallBase {
public:
    PM f; bool b; char pad[7];
    CMessageProcess_CMessageCallImp_CEntrance_Message_MsgPlayerHaveDisappeared(PM g) : f(g), b(true) {}
    virtual void v0();
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct Id { void* p; Id(void* q) : p(q) {} };
extern "C" void func_0010C250(int a, Id id, void* obj);
extern "C" void func_003790D0(int unused, int a) {
    Id id(D_007ECC88);
    func_0010C250(a, id, new CMessageProcess_CMessageCallImp_CEntrance_Message_MsgPlayerHaveDisappeared(&O::func_0037ADC0));
}
