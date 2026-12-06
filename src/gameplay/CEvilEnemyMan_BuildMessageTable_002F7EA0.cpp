#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
struct T84A3 { f32 v[3]; };
struct T84Nm { const char* s; T84Nm(const char* p) : s(p) {} };
extern "C" T84A3 D_0075F350;
extern "C" T84A3 D_0075F360;
extern "C" char D_007A9978[];
extern "C" char D_007A99C8[];
class CMessageProcess_MessageCallBase {
public:
    CMessageProcess_MessageCallBase() {}
    virtual void v0();
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
class CMessageProcess_CMessageCallImp_CEvilEnemyMan_Message_MsgYouGoIntoSwitchID : public CMessageProcess_MessageCallBase {
public:
    f32 x, y, z;
    u8 b10;
    char pad11[7];
    CMessageProcess_CMessageCallImp_CEvilEnemyMan_Message_MsgYouGoIntoSwitchID(T84A3 a) : x(a.v[0]), y(a.v[1]), z(a.v[2]) { b10 = 1; }
    virtual void v0();
};
class CMessageProcess_CMessageCallImp_CEvilEnemyMan_Message_MsgYouGoOutFromSwitchID : public CMessageProcess_MessageCallBase {
public:
    f32 x, y, z;
    u8 b10;
    char pad11[7];
    CMessageProcess_CMessageCallImp_CEvilEnemyMan_Message_MsgYouGoOutFromSwitchID(T84A3 a) : x(a.v[0]), y(a.v[1]), z(a.v[2]) { b10 = 1; }
    virtual void v0();
};
extern "C" void func_0010C250(void* p, T84Nm n, CMessageProcess_MessageCallBase* o);
extern "C" void CEvilEnemyMan_BuildMessageTable(void* self, void* p) {
    {
        T84Nm n(D_007A9978);
        func_0010C250(p, n, new CMessageProcess_CMessageCallImp_CEvilEnemyMan_Message_MsgYouGoIntoSwitchID(D_0075F350));
    }
    {
        T84Nm n(D_007A99C8);
        func_0010C250(p, n, new CMessageProcess_CMessageCallImp_CEvilEnemyMan_Message_MsgYouGoOutFromSwitchID(D_0075F360));
    }
}
/* CEvilEnemyMan_BuildMessageTable was func_002F7EA0 (address 0x002F7EA0); evidence: analysis/naming/names.csv */
