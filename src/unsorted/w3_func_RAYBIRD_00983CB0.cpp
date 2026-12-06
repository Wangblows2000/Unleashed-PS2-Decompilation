/*
 * func_00983CB0 -- PS2ROOT/BIN/RAYBIRD.BIN, 0x00983CB0, 520 bytes. Generated from the w3_register_new_vec3_obj pattern (4 items):
 * per item, func_0010C250(list, key, new C_<vt>(D_<vec>)); key built from an address through a one-word key object
 * (sign-extended to long); C_<vt> derives from CMessageProcess_MessageCallBase_RAYBIRD (inline empty constructor), takes a 3-float vector by
 * value into x/y/z and clears the byte at +0x10. First argument unused. Names unknown (address-based).
 */
#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct CMessageProcess_MessageCallBase_RAYBIRD {
    CMessageProcess_MessageCallBase_RAYBIRD() {}
    virtual ~CMessageProcess_MessageCallBase_RAYBIRD();
};
extern "C" void func_0010C250(void* list, long key, CMessageProcess_MessageCallBase_RAYBIRD* obj);
struct CMessageProcess_CMessageCallImp_BossEggRaybird_Message_MsgDamage : CMessageProcess_MessageCallBase_RAYBIRD {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossEggRaybird_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossEggRaybird_Message_MsgDamage();
};
struct CMessageProcess_CMessageCallImp_BossEggRaybird_Message_MsgGetHomingAttackPriority : CMessageProcess_MessageCallBase_RAYBIRD {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossEggRaybird_Message_MsgGetHomingAttackPriority(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossEggRaybird_Message_MsgGetHomingAttackPriority();
};
struct CMessageProcess_CMessageCallImp_BossEggRaybird_Message_MsgGetHomingAttackPosition : CMessageProcess_MessageCallBase_RAYBIRD {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossEggRaybird_Message_MsgGetHomingAttackPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossEggRaybird_Message_MsgGetHomingAttackPosition();
};
struct CMessageProcess_CMessageCallImp_BossEggRaybird_Message_MsgDecideHomingAttackTarget : CMessageProcess_MessageCallBase_RAYBIRD {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossEggRaybird_Message_MsgDecideHomingAttackTarget(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossEggRaybird_Message_MsgDecideHomingAttackTarget();
};
extern "C" {
extern UnkVec3Arr D_0098CD80;
extern UnkVec3Arr D_0098CD90;
extern UnkVec3Arr D_0098CDA0;
extern UnkVec3Arr D_0098CDB0;
extern u8 D_0098CE98[];
extern u8 D_0098CF18[];
extern u8 D_0098CF68[];
extern u8 D_0098CFB8[];
}
extern "C" void func_00983CB0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_0098CE98);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossEggRaybird_Message_MsgDamage(D_0098CD80));
    }
    {
        UnkKeyFromAddr k(D_0098CF18);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossEggRaybird_Message_MsgGetHomingAttackPriority(D_0098CD90));
    }
    {
        UnkKeyFromAddr k(D_0098CF68);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossEggRaybird_Message_MsgGetHomingAttackPosition(D_0098CDA0));
    }
    {
        UnkKeyFromAddr k(D_0098CFB8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossEggRaybird_Message_MsgDecideHomingAttackTarget(D_0098CDB0));
    }
}
