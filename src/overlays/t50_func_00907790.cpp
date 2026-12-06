#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct C_00866670 {
    C_00866670() {}
    virtual ~C_00866670();
};
extern "C" void func_0010C250(void* list, long key, C_00866670* obj);
struct CMessageProcess_CMessageCallImp_EnmBigMother_Message_MsgGetPosition : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmBigMother_Message_MsgGetPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmBigMother_Message_MsgGetPosition();
};
struct CMessageProcess_CMessageCallImp_EnmBigMother_Message_MsgDamage : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmBigMother_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmBigMother_Message_MsgDamage();
};
struct CMessageProcess_CMessageCallImp_EnmBigMother_Message_MsgHitEventCollision : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmBigMother_Message_MsgHitEventCollision(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmBigMother_Message_MsgHitEventCollision();
};
struct CMessageProcess_CMessageCallImp_EnmBigMother_Message_MsgGetDamageInfo : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmBigMother_Message_MsgGetDamageInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmBigMother_Message_MsgGetDamageInfo();
};
struct CMessageProcess_CMessageCallImp_EnmBigMother_Message_MsgDead : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmBigMother_Message_MsgDead(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmBigMother_Message_MsgDead();
};
extern "C" {
extern UnkVec3Arr D_00971C38;
extern UnkVec3Arr D_00971C48;
extern UnkVec3Arr D_00971C58;
extern UnkVec3Arr D_00971C68;
extern UnkVec3Arr D_00971C78;
extern u8 D_00972778[];
extern u8 D_00972888[];
extern u8 D_009729C8[];
extern u8 D_00972AC8[];
extern u8 D_00972BD8[];
}
extern "C" void func_00907790(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_009729C8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmBigMother_Message_MsgGetPosition(D_00971C38));
    }
    {
        UnkKeyFromAddr k(D_00972778);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmBigMother_Message_MsgDamage(D_00971C48));
    }
    {
        UnkKeyFromAddr k(D_00972888);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmBigMother_Message_MsgHitEventCollision(D_00971C58));
    }
    {
        UnkKeyFromAddr k(D_00972AC8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmBigMother_Message_MsgGetDamageInfo(D_00971C68));
    }
    {
        UnkKeyFromAddr k(D_00972BD8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmBigMother_Message_MsgDead(D_00971C78));
    }
}
