/*
 * EnmDarkGaiaEye_RegisterMessageHandlers -- SLUS_218.46, 0x004D7490, 760 bytes. Generated from the w3_register_new_vec3_obj pattern (6 items):
 * per item, func_0010C250(list, key, new C_<vt>(D_<vec>)); key built from an address through a one-word key object
 * (sign-extended to long); C_<vt> derives from CMessageProcess_MessageCallBase (inline empty constructor), takes a 3-float vector by
 * value into x/y/z and clears the byte at +0x10. First argument unused. Names unknown (address-based).
 */
#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct CMessageProcess_MessageCallBase {
    CMessageProcess_MessageCallBase() {}
    virtual ~CMessageProcess_MessageCallBase();
};
extern "C" void func_0010C250(void* list, long key, CMessageProcess_MessageCallBase* obj);
struct CMessageProcess_CMessageCallImp_EnmDarkGaiaEye_Message_MsgHitEventCollision : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmDarkGaiaEye_Message_MsgHitEventCollision(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmDarkGaiaEye_Message_MsgHitEventCollision();
};
struct CMessageProcess_CMessageCallImp_EnmDarkGaiaEye_Message_MsgGetVariable : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmDarkGaiaEye_Message_MsgGetVariable(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmDarkGaiaEye_Message_MsgGetVariable();
};
struct CMessageProcess_CMessageCallImp_EnmDarkGaiaEye_Message_MsgGetHomingAttackPriority : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmDarkGaiaEye_Message_MsgGetHomingAttackPriority(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmDarkGaiaEye_Message_MsgGetHomingAttackPriority();
};
struct CMessageProcess_CMessageCallImp_EnmDarkGaiaEye_Message_MsgGetHomingAttackPosition : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmDarkGaiaEye_Message_MsgGetHomingAttackPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmDarkGaiaEye_Message_MsgGetHomingAttackPosition();
};
struct CMessageProcess_CMessageCallImp_EnmDarkGaiaEye_Message_MsgDamage : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmDarkGaiaEye_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmDarkGaiaEye_Message_MsgDamage();
};
struct CMessageProcess_CMessageCallImp_EnmDarkGaiaEye_Message_MsgSwitchOn : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmDarkGaiaEye_Message_MsgSwitchOn(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmDarkGaiaEye_Message_MsgSwitchOn();
};
extern "C" {
extern UnkVec3Arr D_00767750;
extern UnkVec3Arr D_00767760;
extern UnkVec3Arr D_00767770;
extern UnkVec3Arr D_00767780;
extern UnkVec3Arr D_00767790;
extern UnkVec3Arr D_007677A0;
extern u8 D_007A9938[];
extern u8 D_007B8438[];
extern u8 D_007BC418[];
extern u8 D_007BC508[];
extern u8 D_007BDDB8[];
extern u8 D_007BDE08[];
}
extern "C" void EnmDarkGaiaEye_RegisterMessageHandlers(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_007A9938);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmDarkGaiaEye_Message_MsgHitEventCollision(D_00767750));
    }
    {
        UnkKeyFromAddr k(D_007BC418);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmDarkGaiaEye_Message_MsgGetVariable(D_00767760));
    }
    {
        UnkKeyFromAddr k(D_007BDDB8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmDarkGaiaEye_Message_MsgGetHomingAttackPriority(D_00767770));
    }
    {
        UnkKeyFromAddr k(D_007BDE08);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmDarkGaiaEye_Message_MsgGetHomingAttackPosition(D_00767780));
    }
    {
        UnkKeyFromAddr k(D_007B8438);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmDarkGaiaEye_Message_MsgDamage(D_00767790));
    }
    {
        UnkKeyFromAddr k(D_007BC508);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmDarkGaiaEye_Message_MsgSwitchOn(D_007677A0));
    }
}
/* EnmDarkGaiaEye_RegisterMessageHandlers was func_004D7490 (address 0x004D7490); evidence: analysis/naming/names.csv */
