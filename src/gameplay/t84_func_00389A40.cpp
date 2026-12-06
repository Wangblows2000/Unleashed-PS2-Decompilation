#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
struct T84A3 { f32 v[3]; };
struct T84Nm { const char* s; T84Nm(const char* p) : s(p) {} };
extern "C" T84A3 D_007610D0;
extern "C" T84A3 D_007610E0;
extern "C" char D_007A9938[];
extern "C" char D_007D55E8[];
class CMessageProcess_MessageCallBase {
public:
    CMessageProcess_MessageCallBase() {}
    virtual void v0();
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
class CMessageProcess_CMessageCallImp_CScenarioPlay_Message_MsgHitEventCollision : public CMessageProcess_MessageCallBase {
public:
    f32 x, y, z;
    u8 b10;
    char pad11[7];
    CMessageProcess_CMessageCallImp_CScenarioPlay_Message_MsgHitEventCollision(T84A3 a) : x(a.v[0]), y(a.v[1]), z(a.v[2]) { b10 = 0; }
    virtual void v0();
};
class CMessageProcess_CMessageCallImp_CScenarioPlay_Message_MsgTellCSD : public CMessageProcess_MessageCallBase {
public:
    f32 x, y, z;
    u8 b10;
    char pad11[7];
    CMessageProcess_CMessageCallImp_CScenarioPlay_Message_MsgTellCSD(T84A3 a) : x(a.v[0]), y(a.v[1]), z(a.v[2]) { b10 = 1; }
    virtual void v0();
};
extern "C" void func_0010C250(void* p, T84Nm n, CMessageProcess_MessageCallBase* o);
extern "C" void func_00389A40(void* self, void* p) {
    {
        T84Nm n(D_007A9938);
        func_0010C250(p, n, new CMessageProcess_CMessageCallImp_CScenarioPlay_Message_MsgHitEventCollision(D_007610D0));
    }
    {
        T84Nm n(D_007D55E8);
        func_0010C250(p, n, new CMessageProcess_CMessageCallImp_CScenarioPlay_Message_MsgTellCSD(D_007610E0));
    }
}
