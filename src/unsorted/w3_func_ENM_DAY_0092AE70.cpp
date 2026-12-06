/*
 * func_0092AE70 -- PS2ROOT/BIN/ENM_DAY.BIN, 0x0092AE70, 640 bytes. Generated from the w3_register_new_vec3_obj pattern (5 items):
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
struct CMessageProcess_CMessageCallImp_EnmEggShackle_Message_MsgGetPosition : CMessageProcess_MessageCallBase_ENM_DAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmEggShackle_Message_MsgGetPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmEggShackle_Message_MsgGetPosition();
};
struct CMessageProcess_CMessageCallImp_EnmEggShackle_Message_MsgDamage : CMessageProcess_MessageCallBase_ENM_DAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmEggShackle_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmEggShackle_Message_MsgDamage();
};
struct CMessageProcess_CMessageCallImp_EnmEggShackle_Message_MsgHitEventCollision : CMessageProcess_MessageCallBase_ENM_DAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmEggShackle_Message_MsgHitEventCollision(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmEggShackle_Message_MsgHitEventCollision();
};
struct CMessageProcess_CMessageCallImp_EnmEggShackle_Message_MsgGetHomingAttackPriority : CMessageProcess_MessageCallBase_ENM_DAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmEggShackle_Message_MsgGetHomingAttackPriority(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmEggShackle_Message_MsgGetHomingAttackPriority();
};
struct CMessageProcess_CMessageCallImp_EnmEggShackle_Message_MsgGetHomingAttackPosition : CMessageProcess_MessageCallBase_ENM_DAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmEggShackle_Message_MsgGetHomingAttackPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmEggShackle_Message_MsgGetHomingAttackPosition();
};
extern "C" {
extern UnkVec3Arr D_0093C100;
extern UnkVec3Arr D_0093C110;
extern UnkVec3Arr D_0093C120;
extern UnkVec3Arr D_0093C130;
extern UnkVec3Arr D_0093C140;
extern u8 D_0093C338[];
extern u8 D_0093C3B8[];
extern u8 D_0093C408[];
extern u8 D_0093CF78[];
extern u8 D_0093D128[];
}
extern "C" void func_0092AE70(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_0093CF78);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmEggShackle_Message_MsgGetPosition(D_0093C100));
    }
    {
        UnkKeyFromAddr k(D_0093C338);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmEggShackle_Message_MsgDamage(D_0093C110));
    }
    {
        UnkKeyFromAddr k(D_0093D128);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmEggShackle_Message_MsgHitEventCollision(D_0093C120));
    }
    {
        UnkKeyFromAddr k(D_0093C3B8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmEggShackle_Message_MsgGetHomingAttackPriority(D_0093C130));
    }
    {
        UnkKeyFromAddr k(D_0093C408);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmEggShackle_Message_MsgGetHomingAttackPosition(D_0093C140));
    }
}
