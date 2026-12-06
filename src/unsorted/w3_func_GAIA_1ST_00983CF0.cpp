/*
 * func_00983CF0 -- PS2ROOT/BIN/GAIA_1ST.BIN, 0x00983CF0, 520 bytes. Generated from the w3_register_new_vec3_obj pattern (4 items):
 * per item, func_0010C250(list, key, new C_<vt>(D_<vec>)); key built from an address through a one-word key object
 * (sign-extended to long); C_<vt> derives from CMessageProcess_MessageCallBase_GAIA_1ST (inline empty constructor), takes a 3-float vector by
 * value into x/y/z and clears the byte at +0x10. First argument unused. Names unknown (address-based).
 */
#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct CMessageProcess_MessageCallBase_GAIA_1ST {
    CMessageProcess_MessageCallBase_GAIA_1ST() {}
    virtual ~CMessageProcess_MessageCallBase_GAIA_1ST();
};
extern "C" void func_0010C250(void* list, long key, CMessageProcess_MessageCallBase_GAIA_1ST* obj);
struct CMessageProcess_CMessageCallImp_BossDarkGaiaFirst_Message_MsgDamage : CMessageProcess_MessageCallBase_GAIA_1ST {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossDarkGaiaFirst_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossDarkGaiaFirst_Message_MsgDamage();
};
struct CMessageProcess_CMessageCallImp_BossDarkGaiaFirst_Message_MsgHitEventCollision : CMessageProcess_MessageCallBase_GAIA_1ST {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossDarkGaiaFirst_Message_MsgHitEventCollision(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossDarkGaiaFirst_Message_MsgHitEventCollision();
};
struct CMessageProcess_CMessageCallImp_BossDarkGaiaFirst_Message_MsgGetDamageInfo : CMessageProcess_MessageCallBase_GAIA_1ST {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossDarkGaiaFirst_Message_MsgGetDamageInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossDarkGaiaFirst_Message_MsgGetDamageInfo();
};
struct CMessageProcess_CMessageCallImp_BossDarkGaiaFirst_Message_MsgDamageSuccess : CMessageProcess_MessageCallBase_GAIA_1ST {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossDarkGaiaFirst_Message_MsgDamageSuccess(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossDarkGaiaFirst_Message_MsgDamageSuccess();
};
extern "C" {
extern UnkVec3Arr D_0098DD80;
extern UnkVec3Arr D_0098DD90;
extern UnkVec3Arr D_0098DDA0;
extern UnkVec3Arr D_0098DDB0;
extern u8 D_0098E138[];
extern u8 D_0098E178[];
extern u8 D_0098E1E8[];
extern u8 D_0098E228[];
}
extern "C" void func_00983CF0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_0098E138);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossDarkGaiaFirst_Message_MsgDamage(D_0098DD80));
    }
    {
        UnkKeyFromAddr k(D_0098E178);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossDarkGaiaFirst_Message_MsgHitEventCollision(D_0098DD90));
    }
    {
        UnkKeyFromAddr k(D_0098E1E8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossDarkGaiaFirst_Message_MsgGetDamageInfo(D_0098DDA0));
    }
    {
        UnkKeyFromAddr k(D_0098E228);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossDarkGaiaFirst_Message_MsgDamageSuccess(D_0098DDB0));
    }
}
