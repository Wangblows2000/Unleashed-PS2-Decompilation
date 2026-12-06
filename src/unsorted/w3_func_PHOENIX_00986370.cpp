/*
 * func_00986370 -- PS2ROOT/BIN/PHOENIX.BIN, 0x00986370, 880 bytes. Generated from the w3_register_new_vec3_obj pattern (7 items):
 * per item, func_0010C250(list, key, new C_<vt>(D_<vec>)); key built from an address through a one-word key object
 * (sign-extended to long); C_<vt> derives from CMessageProcess_MessageCallBase_PHOENIX (inline empty constructor), takes a 3-float vector by
 * value into x/y/z and clears the byte at +0x10. First argument unused. Names unknown (address-based).
 */
#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct CMessageProcess_MessageCallBase_PHOENIX {
    CMessageProcess_MessageCallBase_PHOENIX() {}
    virtual ~CMessageProcess_MessageCallBase_PHOENIX();
};
extern "C" void func_0010C250(void* list, long key, CMessageProcess_MessageCallBase_PHOENIX* obj);
struct CMessageProcess_CMessageCallImp_BossPhoenix_Message_MsgDamage : CMessageProcess_MessageCallBase_PHOENIX {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossPhoenix_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossPhoenix_Message_MsgDamage();
};
struct CMessageProcess_CMessageCallImp_BossPhoenix_Message_MsgHitEventCollision : CMessageProcess_MessageCallBase_PHOENIX {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossPhoenix_Message_MsgHitEventCollision(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossPhoenix_Message_MsgHitEventCollision();
};
struct CMessageProcess_CMessageCallImp_BossPhoenix_Message_MsgPlayActorMotion : CMessageProcess_MessageCallBase_PHOENIX {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossPhoenix_Message_MsgPlayActorMotion(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossPhoenix_Message_MsgPlayActorMotion();
};
struct CMessageProcess_CMessageCallImp_BossPhoenix_Message_MsgPlayActorRelease : CMessageProcess_MessageCallBase_PHOENIX {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossPhoenix_Message_MsgPlayActorRelease(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossPhoenix_Message_MsgPlayActorRelease();
};
struct C_0086BC40 : CMessageProcess_MessageCallBase_PHOENIX {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086BC40(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086BC40();
};
struct CMessageProcess_CMessageCallImp_BossPhoenix_Message_MsgGetVariable : CMessageProcess_MessageCallBase_PHOENIX {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossPhoenix_Message_MsgGetVariable(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossPhoenix_Message_MsgGetVariable();
};
struct CMessageProcess_CMessageCallImp_BossPhoenix_Message_MsgGetDamageInfo : CMessageProcess_MessageCallBase_PHOENIX {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossPhoenix_Message_MsgGetDamageInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossPhoenix_Message_MsgGetDamageInfo();
};
extern "C" {
extern UnkVec3Arr D_0099D140;
extern UnkVec3Arr D_0099D150;
extern UnkVec3Arr D_0099D160;
extern UnkVec3Arr D_0099D170;
extern UnkVec3Arr D_0099D180;
extern UnkVec3Arr D_0099D190;
extern UnkVec3Arr D_0099D1A0;
extern u8 D_0099E088[];
extern u8 D_0099E0F8[];
extern u8 D_0099E678[];
extern u8 D_0099ED88[];
extern u8 D_0099EDC8[];
extern u8 D_0099EE08[];
extern u8 D_0099EE48[];
}
extern "C" void func_00986370(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_0099E678);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossPhoenix_Message_MsgDamage(D_0099D140));
    }
    {
        UnkKeyFromAddr k(D_0099E088);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossPhoenix_Message_MsgHitEventCollision(D_0099D150));
    }
    {
        UnkKeyFromAddr k(D_0099ED88);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossPhoenix_Message_MsgPlayActorMotion(D_0099D160));
    }
    {
        UnkKeyFromAddr k(D_0099EDC8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossPhoenix_Message_MsgPlayActorRelease(D_0099D170));
    }
    {
        UnkKeyFromAddr k(D_0099EE08);
        func_0010C250(list, k.v, new C_0086BC40(D_0099D180));
    }
    {
        UnkKeyFromAddr k(D_0099EE48);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossPhoenix_Message_MsgGetVariable(D_0099D190));
    }
    {
        UnkKeyFromAddr k(D_0099E0F8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossPhoenix_Message_MsgGetDamageInfo(D_0099D1A0));
    }
}
