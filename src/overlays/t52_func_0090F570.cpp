#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct CMessageProcess_MessageCallBase_ENM_NIGH {
    CMessageProcess_MessageCallBase_ENM_NIGH() {}
    virtual ~CMessageProcess_MessageCallBase_ENM_NIGH();
};
extern "C" void func_0010C250(void* list, long key, CMessageProcess_MessageCallBase_ENM_NIGH* obj);
struct CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgGetPosition : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgGetPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgGetPosition();
};
struct CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgDamage : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgDamage();
};
struct CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgHitEventCollision : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgHitEventCollision(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgHitEventCollision();
};
struct CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgGetDamageInfo : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgGetDamageInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgGetDamageInfo();
};
struct CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgCanCatching : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgCanCatching(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgCanCatching();
};
struct CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgGetAttackerPosition : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgGetAttackerPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgGetAttackerPosition();
};
struct CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgDead : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgDead(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgDead();
};
extern "C" {
extern UnkVec3Arr D_00971CD0;
extern UnkVec3Arr D_00971CE0;
extern UnkVec3Arr D_00971CF0;
extern UnkVec3Arr D_00971D00;
extern UnkVec3Arr D_00971D10;
extern UnkVec3Arr D_00971D20;
extern UnkVec3Arr D_00971D30;
extern u8 D_00972778[];
extern u8 D_00972888[];
extern u8 D_00972988[];
extern u8 D_009729C8[];
extern u8 D_00972AC8[];
extern u8 D_00972BD8[];
extern u8 D_00975328[];
}
extern "C" void func_0090F570(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_009729C8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgGetPosition(D_00971CD0));
    }
    {
        UnkKeyFromAddr k(D_00972778);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgDamage(D_00971CE0));
    }
    {
        UnkKeyFromAddr k(D_00972888);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgHitEventCollision(D_00971CF0));
    }
    {
        UnkKeyFromAddr k(D_00972AC8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgGetDamageInfo(D_00971D00));
    }
    {
        UnkKeyFromAddr k(D_00972988);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgCanCatching(D_00971D10));
    }
    {
        UnkKeyFromAddr k(D_00975328);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgGetAttackerPosition(D_00971D20));
    }
    {
        UnkKeyFromAddr k(D_00972BD8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmTitan_Message_MsgDead(D_00971D30));
    }
}
