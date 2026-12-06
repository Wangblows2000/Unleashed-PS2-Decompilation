/*
 * GimSonicShrineRobo_RegisterMessageHandlers -- SLUS_218.46, 0x00473620, 520 bytes. Generated from the w3_register_new_vec3_obj pattern (4 items):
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
struct CMessageProcess_CMessageCallImp_GimSonicShrineRobo_Message_MsgDamage : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimSonicShrineRobo_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimSonicShrineRobo_Message_MsgDamage();
};
struct CMessageProcess_CMessageCallImp_GimSonicShrineRobo_Message_MsgHitEventCollision : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimSonicShrineRobo_Message_MsgHitEventCollision(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimSonicShrineRobo_Message_MsgHitEventCollision();
};
struct CMessageProcess_CMessageCallImp_GimSonicShrineRobo_Message_MsgGetDamageInfo : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimSonicShrineRobo_Message_MsgGetDamageInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimSonicShrineRobo_Message_MsgGetDamageInfo();
};
struct CMessageProcess_CMessageCallImp_GimSonicShrineRobo_Message_MsgDamageSuccess : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimSonicShrineRobo_Message_MsgDamageSuccess(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimSonicShrineRobo_Message_MsgDamageSuccess();
};
extern "C" {
extern UnkVec3Arr D_007662D0;
extern UnkVec3Arr D_007662E0;
extern UnkVec3Arr D_007662F0;
extern UnkVec3Arr D_00766300;
extern u8 D_007A9938[];
extern u8 D_007B73F8[];
extern u8 D_007B8438[];
extern u8 D_007C79F8[];
}
extern "C" void GimSonicShrineRobo_RegisterMessageHandlers(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_007B8438);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimSonicShrineRobo_Message_MsgDamage(D_007662D0));
    }
    {
        UnkKeyFromAddr k(D_007A9938);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimSonicShrineRobo_Message_MsgHitEventCollision(D_007662E0));
    }
    {
        UnkKeyFromAddr k(D_007C79F8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimSonicShrineRobo_Message_MsgGetDamageInfo(D_007662F0));
    }
    {
        UnkKeyFromAddr k(D_007B73F8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimSonicShrineRobo_Message_MsgDamageSuccess(D_00766300));
    }
}
/* GimSonicShrineRobo_RegisterMessageHandlers was func_00473620 (address 0x00473620); evidence: analysis/naming/names.csv */
