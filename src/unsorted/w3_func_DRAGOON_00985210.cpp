/*
 * func_00985210 -- PS2ROOT/BIN/DRAGOON.BIN, 0x00985210, 760 bytes. Generated from the w3_register_new_vec3_obj pattern (6 items):
 * per item, func_0010C250(list, key, new C_<vt>(D_<vec>)); key built from an address through a one-word key object
 * (sign-extended to long); C_<vt> derives from CMessageProcess_MessageCallBase_DRAGOON (inline empty constructor), takes a 3-float vector by
 * value into x/y/z and clears the byte at +0x10. First argument unused. Names unknown (address-based).
 */
#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct CMessageProcess_MessageCallBase_DRAGOON {
    CMessageProcess_MessageCallBase_DRAGOON() {}
    virtual ~CMessageProcess_MessageCallBase_DRAGOON();
};
extern "C" void func_0010C250(void* list, long key, CMessageProcess_MessageCallBase_DRAGOON* obj);
struct CMessageProcess_CMessageCallImp_BossEggDragoon_Message_MsgDamage : CMessageProcess_MessageCallBase_DRAGOON {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossEggDragoon_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossEggDragoon_Message_MsgDamage();
};
struct CMessageProcess_CMessageCallImp_BossEggDragoon_Message_MsgHitEventCollision : CMessageProcess_MessageCallBase_DRAGOON {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossEggDragoon_Message_MsgHitEventCollision(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossEggDragoon_Message_MsgHitEventCollision();
};
struct CMessageProcess_CMessageCallImp_BossEggDragoon_Message_MsgGetDamageInfo : CMessageProcess_MessageCallBase_DRAGOON {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossEggDragoon_Message_MsgGetDamageInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossEggDragoon_Message_MsgGetDamageInfo();
};
struct CMessageProcess_CMessageCallImp_BossEggDragoon_Message_MsgGetPosition : CMessageProcess_MessageCallBase_DRAGOON {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossEggDragoon_Message_MsgGetPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossEggDragoon_Message_MsgGetPosition();
};
struct CMessageProcess_CMessageCallImp_BossEggDragoon_Message_MsgGetDamageSuccessInfo : CMessageProcess_MessageCallBase_DRAGOON {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossEggDragoon_Message_MsgGetDamageSuccessInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossEggDragoon_Message_MsgGetDamageSuccessInfo();
};
struct CMessageProcess_CMessageCallImp_BossEggDragoon_Message_MsgPlayActorRelease : CMessageProcess_MessageCallBase_DRAGOON {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossEggDragoon_Message_MsgPlayActorRelease(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossEggDragoon_Message_MsgPlayActorRelease();
};
extern "C" {
extern UnkVec3Arr D_00998F80;
extern UnkVec3Arr D_00998F90;
extern UnkVec3Arr D_00998FA0;
extern UnkVec3Arr D_00998FB0;
extern UnkVec3Arr D_00998FC0;
extern UnkVec3Arr D_00998FD0;
extern u8 D_0099A138[];
extern u8 D_0099A178[];
extern u8 D_0099A1E8[];
extern u8 D_0099A228[];
extern u8 D_0099A278[];
extern u8 D_0099A2B8[];
}
extern "C" void func_00985210(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_0099A138);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossEggDragoon_Message_MsgDamage(D_00998F80));
    }
    {
        UnkKeyFromAddr k(D_0099A178);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossEggDragoon_Message_MsgHitEventCollision(D_00998F90));
    }
    {
        UnkKeyFromAddr k(D_0099A1E8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossEggDragoon_Message_MsgGetDamageInfo(D_00998FA0));
    }
    {
        UnkKeyFromAddr k(D_0099A228);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossEggDragoon_Message_MsgGetPosition(D_00998FB0));
    }
    {
        UnkKeyFromAddr k(D_0099A278);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossEggDragoon_Message_MsgGetDamageSuccessInfo(D_00998FC0));
    }
    {
        UnkKeyFromAddr k(D_0099A2B8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossEggDragoon_Message_MsgPlayActorRelease(D_00998FD0));
    }
}
