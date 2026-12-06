#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
struct T84A3 { f32 v[3]; };
struct T84Nm { const char* s; T84Nm(const char* p) : s(p) {} };
extern "C" T84A3 D_0075F150;
extern "C" T84A3 D_0075F160;
extern "C" char D_007B3D68[];
extern "C" char D_007B3CC8[];
class CMessageProcess_MessageCallBase {
public:
    CMessageProcess_MessageCallBase() {}
    virtual void v0();
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
class CMessageProcess_CMessageCallImp_CPlayer3DForwardCamera_Message_MsgBeginBoost : public CMessageProcess_MessageCallBase {
public:
    f32 x, y, z;
    u8 b10;
    char pad11[7];
    CMessageProcess_CMessageCallImp_CPlayer3DForwardCamera_Message_MsgBeginBoost(T84A3 a) : x(a.v[0]), y(a.v[1]), z(a.v[2]) { b10 = 1; }
    virtual void v0();
};
class CMessageProcess_CMessageCallImp_CPlayer3DForwardCamera_Message_MsgEndBoost : public CMessageProcess_MessageCallBase {
public:
    f32 x, y, z;
    u8 b10;
    char pad11[7];
    CMessageProcess_CMessageCallImp_CPlayer3DForwardCamera_Message_MsgEndBoost(T84A3 a) : x(a.v[0]), y(a.v[1]), z(a.v[2]) { b10 = 1; }
    virtual void v0();
};
extern "C" void func_0010C250(void* p, T84Nm n, CMessageProcess_MessageCallBase* o);
extern "C" void CPlayer3DForwardCamera_BuildMessageTable(void* self, void* p) {
    {
        T84Nm n(D_007B3D68);
        func_0010C250(p, n, new CMessageProcess_CMessageCallImp_CPlayer3DForwardCamera_Message_MsgBeginBoost(D_0075F150));
    }
    {
        T84Nm n(D_007B3CC8);
        func_0010C250(p, n, new CMessageProcess_CMessageCallImp_CPlayer3DForwardCamera_Message_MsgEndBoost(D_0075F160));
    }
}
/* CPlayer3DForwardCamera_BuildMessageTable was func_002D6E80 (address 0x002D6E80); evidence: analysis/naming/names.csv */
