/*
 * func_00930D20 -- PS2ROOT/BIN/ENM_DAY.BIN, 0x00930D20, 520 bytes. Generated from the w3_register_new_vec3_obj pattern (4 items):
 * per item, func_0010C250(list, key, new C_<vt>(D_<vec>)); key built from an address through a one-word key object
 * (sign-extended to long); C_<vt> derives from CMessageProcess_MessageCallBase_ENM_DAY (inline empty constructor), takes a 3-float vector by
 * value into x/y/z and clears the byte at +0x10. First argument unused. Names unknown (address-based).
 */
#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct CMessageProcess_MessageCallBase_ENM_DAY {
    CMessageProcess_MessageCallBase_ENM_DAY() {}
    virtual ~CMessageProcess_MessageCallBase_ENM_DAY();
};
extern "C" void func_0010C250(void* list, long key, CMessageProcess_MessageCallBase_ENM_DAY* obj);
struct CMessageProcess_CMessageCallImp_EnmEggFighterMissile_Message_MsgGetPosition : CMessageProcess_MessageCallBase_ENM_DAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmEggFighterMissile_Message_MsgGetPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmEggFighterMissile_Message_MsgGetPosition();
};
struct CMessageProcess_CMessageCallImp_EnmEggFighterMissile_Message_MsgDamage : CMessageProcess_MessageCallBase_ENM_DAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmEggFighterMissile_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmEggFighterMissile_Message_MsgDamage();
};
struct CMessageProcess_CMessageCallImp_EnmEggFighterMissile_Message_MsgGetHomingAttackPriority : CMessageProcess_MessageCallBase_ENM_DAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmEggFighterMissile_Message_MsgGetHomingAttackPriority(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmEggFighterMissile_Message_MsgGetHomingAttackPriority();
};
struct CMessageProcess_CMessageCallImp_EnmEggFighterMissile_Message_MsgGetHomingAttackPosition : CMessageProcess_MessageCallBase_ENM_DAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmEggFighterMissile_Message_MsgGetHomingAttackPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmEggFighterMissile_Message_MsgGetHomingAttackPosition();
};
extern "C" {
extern UnkVec3Arr D_0093C170;
extern UnkVec3Arr D_0093C180;
extern UnkVec3Arr D_0093C190;
extern UnkVec3Arr D_0093C1A0;
extern u8 D_0093C338[];
extern u8 D_0093C3B8[];
extern u8 D_0093C408[];
extern u8 D_0093CF78[];
}
extern "C" void func_00930D20(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_0093CF78);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmEggFighterMissile_Message_MsgGetPosition(D_0093C170));
    }
    {
        UnkKeyFromAddr k(D_0093C338);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmEggFighterMissile_Message_MsgDamage(D_0093C180));
    }
    {
        UnkKeyFromAddr k(D_0093C3B8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmEggFighterMissile_Message_MsgGetHomingAttackPriority(D_0093C190));
    }
    {
        UnkKeyFromAddr k(D_0093C408);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmEggFighterMissile_Message_MsgGetHomingAttackPosition(D_0093C1A0));
    }
}
