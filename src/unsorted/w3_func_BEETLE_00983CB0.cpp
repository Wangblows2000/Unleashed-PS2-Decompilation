/*
 * func_00983CB0 -- PS2ROOT/BIN/BEETLE.BIN, 0x00983CB0, 760 bytes. Generated from the w3_register_new_vec3_obj pattern (6 items):
 * per item, func_0010C250(list, key, new C_<vt>(D_<vec>)); key built from an address through a one-word key object
 * (sign-extended to long); C_<vt> derives from CMessageProcess_MessageCallBase_BEETLE (inline empty constructor), takes a 3-float vector by
 * value into x/y/z and clears the byte at +0x10. First argument unused. Names unknown (address-based).
 */
#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct CMessageProcess_MessageCallBase_BEETLE {
    CMessageProcess_MessageCallBase_BEETLE() {}
    virtual ~CMessageProcess_MessageCallBase_BEETLE();
};
extern "C" void func_0010C250(void* list, long key, CMessageProcess_MessageCallBase_BEETLE* obj);
struct CMessageProcess_CMessageCallImp_BossEggBeetle_Message_MsgDamage : CMessageProcess_MessageCallBase_BEETLE {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossEggBeetle_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossEggBeetle_Message_MsgDamage();
};
struct CMessageProcess_CMessageCallImp_BossEggBeetle_Message_MsgHitEventCollision : CMessageProcess_MessageCallBase_BEETLE {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossEggBeetle_Message_MsgHitEventCollision(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossEggBeetle_Message_MsgHitEventCollision();
};
struct CMessageProcess_CMessageCallImp_BossEggBeetle_Message_MsgGetHomingAttackPriority : CMessageProcess_MessageCallBase_BEETLE {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossEggBeetle_Message_MsgGetHomingAttackPriority(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossEggBeetle_Message_MsgGetHomingAttackPriority();
};
struct CMessageProcess_CMessageCallImp_BossEggBeetle_Message_MsgGetHomingAttackPosition : CMessageProcess_MessageCallBase_BEETLE {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossEggBeetle_Message_MsgGetHomingAttackPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossEggBeetle_Message_MsgGetHomingAttackPosition();
};
struct CMessageProcess_CMessageCallImp_BossEggBeetle_Message_MsgPlayActorMotion : CMessageProcess_MessageCallBase_BEETLE {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossEggBeetle_Message_MsgPlayActorMotion(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossEggBeetle_Message_MsgPlayActorMotion();
};
struct CMessageProcess_CMessageCallImp_BossEggBeetle_Message_MsgPlayActorRelease : CMessageProcess_MessageCallBase_BEETLE {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossEggBeetle_Message_MsgPlayActorRelease(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossEggBeetle_Message_MsgPlayActorRelease();
};
extern "C" {
extern UnkVec3Arr D_00997400;
extern UnkVec3Arr D_00997410;
extern UnkVec3Arr D_00997420;
extern UnkVec3Arr D_00997430;
extern UnkVec3Arr D_00997440;
extern UnkVec3Arr D_00997450;
extern u8 D_009976B8[];
extern u8 D_009976F8[];
extern u8 D_00997778[];
extern u8 D_009977C8[];
extern u8 D_00997808[];
extern u8 D_00997848[];
}
extern "C" void func_00983CB0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_009976B8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossEggBeetle_Message_MsgDamage(D_00997400));
    }
    {
        UnkKeyFromAddr k(D_009976F8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossEggBeetle_Message_MsgHitEventCollision(D_00997410));
    }
    {
        UnkKeyFromAddr k(D_00997778);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossEggBeetle_Message_MsgGetHomingAttackPriority(D_00997420));
    }
    {
        UnkKeyFromAddr k(D_009977C8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossEggBeetle_Message_MsgGetHomingAttackPosition(D_00997430));
    }
    {
        UnkKeyFromAddr k(D_00997808);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossEggBeetle_Message_MsgPlayActorMotion(D_00997440));
    }
    {
        UnkKeyFromAddr k(D_00997848);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossEggBeetle_Message_MsgPlayActorRelease(D_00997450));
    }
}
