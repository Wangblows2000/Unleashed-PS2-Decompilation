#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
struct O {
    void func_00300870(); void func_00300880(); void func_00300890();
    void func_003008A0(); void func_003008B0(); void func_003008C0();
};
typedef void (O::*PM)();
class CMessageProcess_MessageCallBase {
public:
    CMessageProcess_MessageCallBase() {}
    virtual void v0();
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
#define DERIVED(N) \
class N : public CMessageProcess_MessageCallBase { \
public: \
    PM pm; u8 on; char pad[7]; \
    N(PM p) : pm(p), on(1) {} \
    virtual void v0(); \
};
DERIVED(CMessageProcess_CMessageCallImp_CSonicPathCamera_Message_MsgCameraBeginQuickStep)
DERIVED(CMessageProcess_CMessageCallImp_CSonicPathCamera_Message_MsgCameraEndQuickStep)
DERIVED(CMessageProcess_CMessageCallImp_CSonicPathCamera_Message_MsgBeginBoost)
DERIVED(CMessageProcess_CMessageCallImp_CSonicPathCamera_Message_MsgEndBoost)
DERIVED(CMessageProcess_CMessageCallImp_CSonicPathCamera_Message_MsgStartCrashWall)
DERIVED(CMessageProcess_CMessageCallImp_CSonicPathCamera_Message_MsgFinishCrashWall)
struct Key { void* p; Key(void* q) : p(q) {} };
extern "C" char D_007B6DD8[], D_007B6D28[], D_007B3D68[], D_007B3CC8[], D_007C4888[], D_007CCAB8[];
extern "C" void func_0010C250(void* r, Key k, CMessageProcess_MessageCallBase* h);
extern "C" void CSonicPathCamera_BuildMessageTable(void* self, void* r) {
    { Key k(D_007B6DD8); func_0010C250(r, k, new CMessageProcess_CMessageCallImp_CSonicPathCamera_Message_MsgCameraBeginQuickStep(&O::func_00300870)); }
    { Key k(D_007B6D28); func_0010C250(r, k, new CMessageProcess_CMessageCallImp_CSonicPathCamera_Message_MsgCameraEndQuickStep(&O::func_00300880)); }
    { Key k(D_007B3D68); func_0010C250(r, k, new CMessageProcess_CMessageCallImp_CSonicPathCamera_Message_MsgBeginBoost(&O::func_00300890)); }
    { Key k(D_007B3CC8); func_0010C250(r, k, new CMessageProcess_CMessageCallImp_CSonicPathCamera_Message_MsgEndBoost(&O::func_003008A0)); }
    { Key k(D_007C4888); func_0010C250(r, k, new CMessageProcess_CMessageCallImp_CSonicPathCamera_Message_MsgStartCrashWall(&O::func_003008B0)); }
    { Key k(D_007CCAB8); func_0010C250(r, k, new CMessageProcess_CMessageCallImp_CSonicPathCamera_Message_MsgFinishCrashWall(&O::func_003008C0)); }
}
/* CSonicPathCamera_BuildMessageTable was func_00300560 (address 0x00300560); evidence: analysis/naming/names.csv */
