/*
 * func_008FA760 -- PS2ROOT/BIN/ENM_DAY.BIN, 0x008FA760, 520 bytes. Generated from the w3_register_new_vec3_obj pattern (4 items):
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
struct CMessageProcess_CMessageCallImp_EnmEggFighterShield_Message_MsgDamage : CMessageProcess_MessageCallBase_ENM_DAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmEggFighterShield_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmEggFighterShield_Message_MsgDamage();
};
struct CMessageProcess_CMessageCallImp_EnmEggFighterShield_Message_MsgHitEventCollision : CMessageProcess_MessageCallBase_ENM_DAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmEggFighterShield_Message_MsgHitEventCollision(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmEggFighterShield_Message_MsgHitEventCollision();
};
struct CMessageProcess_CMessageCallImp_EnmEggFighterShield_Message_MsgBreakShield : CMessageProcess_MessageCallBase_ENM_DAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmEggFighterShield_Message_MsgBreakShield(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmEggFighterShield_Message_MsgBreakShield();
};
struct CMessageProcess_CMessageCallImp_EnmEggFighterShield_Message_MsgIsBrokenForecast : CMessageProcess_MessageCallBase_ENM_DAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmEggFighterShield_Message_MsgIsBrokenForecast(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmEggFighterShield_Message_MsgIsBrokenForecast();
};
extern "C" {
extern UnkVec3Arr D_0093BD90;
extern UnkVec3Arr D_0093BDA0;
extern UnkVec3Arr D_0093BDB0;
extern UnkVec3Arr D_0093BDC0;
extern u8 D_0093C338[];
extern u8 D_0093D128[];
extern u8 D_0093EE38[];
extern u8 D_00940CA8[];
}
extern "C" void func_008FA760(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_0093C338);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmEggFighterShield_Message_MsgDamage(D_0093BD90));
    }
    {
        UnkKeyFromAddr k(D_0093D128);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmEggFighterShield_Message_MsgHitEventCollision(D_0093BDA0));
    }
    {
        UnkKeyFromAddr k(D_00940CA8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmEggFighterShield_Message_MsgBreakShield(D_0093BDB0));
    }
    {
        UnkKeyFromAddr k(D_0093EE38);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmEggFighterShield_Message_MsgIsBrokenForecast(D_0093BDC0));
    }
}
