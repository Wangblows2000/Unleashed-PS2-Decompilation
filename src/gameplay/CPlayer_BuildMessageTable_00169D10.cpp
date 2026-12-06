#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
struct O {
    void func_0016B490(); void func_0016B4A0(); void func_0016C0E0(); void func_0016B4B0(); void func_0016B4C0(); void func_0016C170(); void func_0016C1C0(); void func_0016C1D0(); void func_0016C1E0(); void func_0016C1F0();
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
DERIVED(CMessageProcess_CMessageCallImp_CPlayer_Message_MsgGetPosition)
DERIVED(CMessageProcess_CMessageCallImp_CPlayer_Message_MsgGetRotation)
DERIVED(CMessageProcess_CMessageCallImp_CPlayer_Message_MsgSetPosition)
DERIVED(CMessageProcess_CMessageCallImp_CPlayer_Message_MsgGetMatrix)
DERIVED(CMessageProcess_CMessageCallImp_CPlayer_Message_MsgGetMatrixReflectOneTimeRotation)
DERIVED(CMessageProcess_CMessageCallImp_CPlayer_Message_MsgGetCameraTargetPosition)
DERIVED(CMessageProcess_CMessageCallImp_CPlayer_Message_MsgSetStartTransform)
DERIVED(CMessageProcess_CMessageCallImp_CPlayer_Message_MsgResetForRestartStage)
DERIVED(CMessageProcess_CMessageCallImp_CPlayer_Message_MsgSetRestartInfo)
DERIVED(CMessageProcess_CMessageCallImp_CPlayer_Message_MsgGetRestartInfo)
struct Key { void* p; Key(void* q) : p(q) {} };
extern "C" char D_007AD858[], D_007AD898[], D_007A7458[], D_007AD8D8[], D_007AD928[], D_007AD978[], D_007A7738[], D_007A77E8[], D_007AD9B8[], D_007AD9F8[];
extern "C" void func_0010C250(void* r, Key k, CMessageProcess_MessageCallBase* h);
extern "C" void CPlayer_BuildMessageTable(void* self, void* r) {
    { Key k(D_007AD858); func_0010C250(r, k, new CMessageProcess_CMessageCallImp_CPlayer_Message_MsgGetPosition(&O::func_0016B490)); }
    { Key k(D_007AD898); func_0010C250(r, k, new CMessageProcess_CMessageCallImp_CPlayer_Message_MsgGetRotation(&O::func_0016B4A0)); }
    { Key k(D_007A7458); func_0010C250(r, k, new CMessageProcess_CMessageCallImp_CPlayer_Message_MsgSetPosition(&O::func_0016C0E0)); }
    { Key k(D_007AD8D8); func_0010C250(r, k, new CMessageProcess_CMessageCallImp_CPlayer_Message_MsgGetMatrix(&O::func_0016B4B0)); }
    { Key k(D_007AD928); func_0010C250(r, k, new CMessageProcess_CMessageCallImp_CPlayer_Message_MsgGetMatrixReflectOneTimeRotation(&O::func_0016B4C0)); }
    { Key k(D_007AD978); func_0010C250(r, k, new CMessageProcess_CMessageCallImp_CPlayer_Message_MsgGetCameraTargetPosition(&O::func_0016C170)); }
    { Key k(D_007A7738); func_0010C250(r, k, new CMessageProcess_CMessageCallImp_CPlayer_Message_MsgSetStartTransform(&O::func_0016C1C0)); }
    { Key k(D_007A77E8); func_0010C250(r, k, new CMessageProcess_CMessageCallImp_CPlayer_Message_MsgResetForRestartStage(&O::func_0016C1D0)); }
    { Key k(D_007AD9B8); func_0010C250(r, k, new CMessageProcess_CMessageCallImp_CPlayer_Message_MsgSetRestartInfo(&O::func_0016C1E0)); }
    { Key k(D_007AD9F8); func_0010C250(r, k, new CMessageProcess_CMessageCallImp_CPlayer_Message_MsgGetRestartInfo(&O::func_0016C1F0)); }
}
/* CPlayer_BuildMessageTable was func_00169D10 (address 0x00169D10); evidence: analysis/naming/names.csv */
