/*
 * func_00983CB0 -- PS2ROOT/BIN/GAIA_2ND.BIN, 0x00983CB0, 640 bytes. Generated from the w3_register_new_vec3_obj pattern (5 items):
 * per item, func_0010C250(list, key, new C_<vt>(D_<vec>)); key built from an address through a one-word key object
 * (sign-extended to long); C_<vt> derives from CMessageProcess_MessageCallBase_GAIA_2ND (inline empty constructor), takes a 3-float vector by
 * value into x/y/z and clears the byte at +0x10. First argument unused. Names unknown (address-based).
 */
#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct CMessageProcess_MessageCallBase_GAIA_2ND {
    CMessageProcess_MessageCallBase_GAIA_2ND() {}
    virtual ~CMessageProcess_MessageCallBase_GAIA_2ND();
};
extern "C" void func_0010C250(void* list, long key, CMessageProcess_MessageCallBase_GAIA_2ND* obj);
struct C_0086F0E0 : CMessageProcess_MessageCallBase_GAIA_2ND {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086F0E0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086F0E0();
};
struct CMessageProcess_CMessageCallImp_BossDarkGaiaSecond_Message_MsgHitEventCollision : CMessageProcess_MessageCallBase_GAIA_2ND {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossDarkGaiaSecond_Message_MsgHitEventCollision(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossDarkGaiaSecond_Message_MsgHitEventCollision();
};
struct C_0086F0C0 : CMessageProcess_MessageCallBase_GAIA_2ND {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086F0C0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086F0C0();
};
struct CMessageProcess_CMessageCallImp_BossDarkGaiaSecond_Message_MsgGetHomingAttackPosition : CMessageProcess_MessageCallBase_GAIA_2ND {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossDarkGaiaSecond_Message_MsgGetHomingAttackPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossDarkGaiaSecond_Message_MsgGetHomingAttackPosition();
};
struct CMessageProcess_CMessageCallImp_BossDarkGaiaSecond_Message_MsgDecideHomingAttackTarget : CMessageProcess_MessageCallBase_GAIA_2ND {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossDarkGaiaSecond_Message_MsgDecideHomingAttackTarget(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossDarkGaiaSecond_Message_MsgDecideHomingAttackTarget();
};
extern "C" {
extern UnkVec3Arr D_0099D000;
extern UnkVec3Arr D_0099D010;
extern UnkVec3Arr D_0099D020;
extern UnkVec3Arr D_0099D030;
extern UnkVec3Arr D_0099D040;
extern u8 D_0099D458[];
extern u8 D_0099D498[];
extern u8 D_0099D518[];
extern u8 D_0099D568[];
extern u8 D_0099D5B8[];
}
extern "C" void func_00983CB0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_0099D458);
        func_0010C250(list, k.v, new C_0086F0E0(D_0099D000));
    }
    {
        UnkKeyFromAddr k(D_0099D498);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossDarkGaiaSecond_Message_MsgHitEventCollision(D_0099D010));
    }
    {
        UnkKeyFromAddr k(D_0099D518);
        func_0010C250(list, k.v, new C_0086F0C0(D_0099D020));
    }
    {
        UnkKeyFromAddr k(D_0099D568);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossDarkGaiaSecond_Message_MsgGetHomingAttackPosition(D_0099D030));
    }
    {
        UnkKeyFromAddr k(D_0099D5B8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossDarkGaiaSecond_Message_MsgDecideHomingAttackTarget(D_0099D040));
    }
}
