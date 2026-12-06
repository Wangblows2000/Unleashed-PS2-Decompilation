#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
struct T84A3 { f32 v[3]; };
struct T84Nm { const char* s; T84Nm(const char* p) : s(p) {} };
extern "C" T84A3 D_0075EE28;
extern "C" T84A3 D_0075EE38;
extern "C" char D_007B6DD8[];
extern "C" char D_007B6D28[];
class CMessageProcess_MessageCallBase {
public:
    CMessageProcess_MessageCallBase() {}
    virtual void v0();
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
class CMessageProcess_CMessageCallImp_CPlayer3DNormalCamera3_Message_MsgCameraBeginQuickStep : public CMessageProcess_MessageCallBase {
public:
    f32 x, y, z;
    u8 b10;
    char pad11[7];
    CMessageProcess_CMessageCallImp_CPlayer3DNormalCamera3_Message_MsgCameraBeginQuickStep(T84A3 a) : x(a.v[0]), y(a.v[1]), z(a.v[2]) { b10 = 1; }
    virtual void v0();
};
class CMessageProcess_CMessageCallImp_CPlayer3DNormalCamera3_Message_MsgCameraEndQuickStep : public CMessageProcess_MessageCallBase {
public:
    f32 x, y, z;
    u8 b10;
    char pad11[7];
    CMessageProcess_CMessageCallImp_CPlayer3DNormalCamera3_Message_MsgCameraEndQuickStep(T84A3 a) : x(a.v[0]), y(a.v[1]), z(a.v[2]) { b10 = 1; }
    virtual void v0();
};
extern "C" void func_0010C250(void* p, T84Nm n, CMessageProcess_MessageCallBase* o);
extern "C" void CPlayer3DNormalCamera3_BuildMessageTable(void* self, void* p) {
    {
        T84Nm n(D_007B6DD8);
        func_0010C250(p, n, new CMessageProcess_CMessageCallImp_CPlayer3DNormalCamera3_Message_MsgCameraBeginQuickStep(D_0075EE28));
    }
    {
        T84Nm n(D_007B6D28);
        func_0010C250(p, n, new CMessageProcess_CMessageCallImp_CPlayer3DNormalCamera3_Message_MsgCameraEndQuickStep(D_0075EE38));
    }
}
/* CPlayer3DNormalCamera3_BuildMessageTable was func_002B2C80 (address 0x002B2C80); evidence: analysis/naming/names.csv */
