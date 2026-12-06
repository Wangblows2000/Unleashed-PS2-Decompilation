/*
 * func_00983CB0 -- PS2ROOT/BIN/LANCER.BIN, 0x00983CB0, 640 bytes. Generated from the w3_register_new_vec3_obj pattern (5 items):
 * per item, func_0010C250(list, key, new C_<vt>(D_<vec>)); key built from an address through a one-word key object
 * (sign-extended to long); C_<vt> derives from CMessageProcess_MessageCallBase_LANCER (inline empty constructor), takes a 3-float vector by
 * value into x/y/z and clears the byte at +0x10. First argument unused. Names unknown (address-based).
 */
#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct CMessageProcess_MessageCallBase_LANCER {
    CMessageProcess_MessageCallBase_LANCER() {}
    virtual ~CMessageProcess_MessageCallBase_LANCER();
};
extern "C" void func_0010C250(void* list, long key, CMessageProcess_MessageCallBase_LANCER* obj);
struct CMessageProcess_CMessageCallImp_BossEggLancer_Message_MsgDamage : CMessageProcess_MessageCallBase_LANCER {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossEggLancer_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossEggLancer_Message_MsgDamage();
};
struct C_0086DC90 : CMessageProcess_MessageCallBase_LANCER {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086DC90(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086DC90();
};
struct CMessageProcess_CMessageCallImp_BossEggLancer_Message_MsgGetHomingAttackPriority : CMessageProcess_MessageCallBase_LANCER {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossEggLancer_Message_MsgGetHomingAttackPriority(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossEggLancer_Message_MsgGetHomingAttackPriority();
};
struct CMessageProcess_CMessageCallImp_BossEggLancer_Message_MsgGetHomingAttackPosition : CMessageProcess_MessageCallBase_LANCER {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossEggLancer_Message_MsgGetHomingAttackPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossEggLancer_Message_MsgGetHomingAttackPosition();
};
struct CMessageProcess_CMessageCallImp_BossEggLancer_Message_MsgSonicReactionAttackPosition : CMessageProcess_MessageCallBase_LANCER {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossEggLancer_Message_MsgSonicReactionAttackPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossEggLancer_Message_MsgSonicReactionAttackPosition();
};
extern "C" {
extern UnkVec3Arr D_0099CE00;
extern UnkVec3Arr D_0099CE10;
extern UnkVec3Arr D_0099CE20;
extern UnkVec3Arr D_0099CE30;
extern UnkVec3Arr D_0099CE40;
extern u8 D_0099D2E8[];
extern u8 D_0099D328[];
extern u8 D_0099D3A8[];
extern u8 D_0099D3F8[];
extern u8 D_0099D448[];
}
extern "C" void func_00983CB0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_0099D2E8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossEggLancer_Message_MsgDamage(D_0099CE00));
    }
    {
        UnkKeyFromAddr k(D_0099D328);
        func_0010C250(list, k.v, new C_0086DC90(D_0099CE10));
    }
    {
        UnkKeyFromAddr k(D_0099D3A8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossEggLancer_Message_MsgGetHomingAttackPriority(D_0099CE20));
    }
    {
        UnkKeyFromAddr k(D_0099D3F8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossEggLancer_Message_MsgGetHomingAttackPosition(D_0099CE30));
    }
    {
        UnkKeyFromAddr k(D_0099D448);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossEggLancer_Message_MsgSonicReactionAttackPosition(D_0099CE40));
    }
}
