#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
struct O {
    void func_00111440();
    void func_00111580();
    void func_00111780();
};
typedef void (O::*PM)();
class CMessageProcess_MessageCallBase {
public:
    CMessageProcess_MessageCallBase() {}
    virtual void v0();
    static void* operator new(u32 n) { return func_000D6BD0(n); }
};
#define HANDLER(V) \
class V : public CMessageProcess_MessageCallBase { \
public: \
    PM f; \
    u8 flag; \
    char pad[7]; \
    V(PM p, u8 fl) : f(p), flag(fl) {} \
    virtual void v0(); \
};
HANDLER(CMessageProcess_CMessageCallImp_CStageDisplay_Message_MsgHitEventCollision)
HANDLER(CMessageProcess_CMessageCallImp_CStageDisplay_Message_MsgYouGoIntoSwitchID)
HANDLER(CMessageProcess_CMessageCallImp_CStageDisplay_Message_MsgYouGoOutFromSwitchID)
struct N { void* p; N(void* q) : p(q) {} };
extern "C" char D_007A9938[];
extern "C" char D_007A9978[];
extern "C" char D_007A99C8[];
extern "C" void func_0010C250(void* reg, N n, CMessageProcess_MessageCallBase* h);
extern "C" void CStageDisplay_BuildMessageTable(void* self, void* reg) {
    {
        N n(D_007A9938);
        func_0010C250(reg, n, new CMessageProcess_CMessageCallImp_CStageDisplay_Message_MsgHitEventCollision(&O::func_00111440, 0));
    }
    {
        N n(D_007A9978);
        func_0010C250(reg, n, new CMessageProcess_CMessageCallImp_CStageDisplay_Message_MsgYouGoIntoSwitchID(&O::func_00111580, 1));
    }
    {
        N n(D_007A99C8);
        func_0010C250(reg, n, new CMessageProcess_CMessageCallImp_CStageDisplay_Message_MsgYouGoOutFromSwitchID(&O::func_00111780, 1));
    }
}
/* CStageDisplay_BuildMessageTable was func_0010E4E0 (address 0x0010E4E0); evidence: analysis/naming/names.csv */
