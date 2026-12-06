/*
 * GimEvilBox_RegisterMessageHandlers -- SLUS_218.46, 0x004CE9B0, 1720 bytes. Generated from the w3_register_new_vec3_obj pattern (14 items):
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
struct CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgDead : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgDead(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgDead();
};
struct CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgDamage : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgDamage();
};
struct CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgCanCatching : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgCanCatching(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgCanCatching();
};
struct CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgGetCenterPosition : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgGetCenterPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgGetCenterPosition();
};
struct CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgGetPosition : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgGetPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgGetPosition();
};
struct CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgSetPosition : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgSetPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgSetPosition();
};
struct CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgGetRotation : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgGetRotation(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgGetRotation();
};
struct CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgSetRotation : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgSetRotation(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgSetRotation();
};
struct CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgSetYouAreCatched : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgSetYouAreCatched(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgSetYouAreCatched();
};
struct CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgSetCatchingInfo : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgSetCatchingInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgSetCatchingInfo();
};
struct CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgSetYouAreReleased : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgSetYouAreReleased(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgSetYouAreReleased();
};
struct CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgIsGround : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgIsGround(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgIsGround();
};
struct CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgRideOnUpdate : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgRideOnUpdate(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgRideOnUpdate();
};
struct CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgIsBrokenForecast : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgIsBrokenForecast(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgIsBrokenForecast();
};
extern "C" {
extern UnkVec3Arr D_007674A0;
extern UnkVec3Arr D_007674B0;
extern UnkVec3Arr D_007674C0;
extern UnkVec3Arr D_007674D0;
extern UnkVec3Arr D_007674E0;
extern UnkVec3Arr D_007674F0;
extern UnkVec3Arr D_00767500;
extern UnkVec3Arr D_00767510;
extern UnkVec3Arr D_00767520;
extern UnkVec3Arr D_00767530;
extern UnkVec3Arr D_00767540;
extern UnkVec3Arr D_00767550;
extern UnkVec3Arr D_00767560;
extern UnkVec3Arr D_00767570;
extern u8 D_007A7418[];
extern u8 D_007A7458[];
extern u8 D_007A9CD8[];
extern u8 D_007AD858[];
extern u8 D_007AD898[];
extern u8 D_007AF5C8[];
extern u8 D_007B8098[];
extern u8 D_007B8438[];
extern u8 D_007C5168[];
extern u8 D_007CAAE8[];
extern u8 D_007D3828[];
extern u8 D_007D38C8[];
extern u8 D_007D3A08[];
extern u8 D_007F8AA8[];
}
extern "C" void GimEvilBox_RegisterMessageHandlers(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_007A9CD8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgDead(D_007674A0));
    }
    {
        UnkKeyFromAddr k(D_007B8438);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgDamage(D_007674B0));
    }
    {
        UnkKeyFromAddr k(D_007CAAE8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgCanCatching(D_007674C0));
    }
    {
        UnkKeyFromAddr k(D_007B8098);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgGetCenterPosition(D_007674D0));
    }
    {
        UnkKeyFromAddr k(D_007AD858);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgGetPosition(D_007674E0));
    }
    {
        UnkKeyFromAddr k(D_007A7458);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgSetPosition(D_007674F0));
    }
    {
        UnkKeyFromAddr k(D_007AD898);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgGetRotation(D_00767500));
    }
    {
        UnkKeyFromAddr k(D_007A7418);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgSetRotation(D_00767510));
    }
    {
        UnkKeyFromAddr k(D_007D3A08);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgSetYouAreCatched(D_00767520));
    }
    {
        UnkKeyFromAddr k(D_007D38C8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgSetCatchingInfo(D_00767530));
    }
    {
        UnkKeyFromAddr k(D_007D3828);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgSetYouAreReleased(D_00767540));
    }
    {
        UnkKeyFromAddr k(D_007AF5C8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgIsGround(D_00767550));
    }
    {
        UnkKeyFromAddr k(D_007F8AA8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgRideOnUpdate(D_00767560));
    }
    {
        UnkKeyFromAddr k(D_007C5168);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimEvilBox_Message_MsgIsBrokenForecast(D_00767570));
    }
}
/* GimEvilBox_RegisterMessageHandlers was func_004CE9B0 (address 0x004CE9B0); evidence: analysis/naming/names.csv */
