#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct CMessageProcess_MessageCallBase_MORAY {
    CMessageProcess_MessageCallBase_MORAY() {}
    virtual ~CMessageProcess_MessageCallBase_MORAY();
};
extern "C" void func_0010C250(void* list, long key, CMessageProcess_MessageCallBase_MORAY* obj);
struct CMessageProcess_CMessageCallImp_BossIceBall_Message_MsgGetDamageInfo : CMessageProcess_MessageCallBase_MORAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossIceBall_Message_MsgGetDamageInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossIceBall_Message_MsgGetDamageInfo();
};
struct CMessageProcess_CMessageCallImp_BossIceBall_Message_MsgHitEventCollision : CMessageProcess_MessageCallBase_MORAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossIceBall_Message_MsgHitEventCollision(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossIceBall_Message_MsgHitEventCollision();
};
struct CMessageProcess_CMessageCallImp_BossIceBall_Message_MsgDamageSuccess : CMessageProcess_MessageCallBase_MORAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossIceBall_Message_MsgDamageSuccess(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~CMessageProcess_CMessageCallImp_BossIceBall_Message_MsgDamageSuccess();
};
extern "C" {
extern UnkVec3Arr D_009A3458;
extern UnkVec3Arr D_009A3468;
extern UnkVec3Arr D_009A3478;
extern u8 D_009A38E8[];
extern u8 D_009A3958[];
extern u8 D_009A4138[];
}
extern "C" void func_00993060(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_009A38E8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossIceBall_Message_MsgGetDamageInfo(D_009A3458));
    }
    {
        UnkKeyFromAddr k(D_009A3958);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossIceBall_Message_MsgHitEventCollision(D_009A3468));
    }
    {
        UnkKeyFromAddr k(D_009A4138);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossIceBall_Message_MsgDamageSuccess(D_009A3478));
    }
}
