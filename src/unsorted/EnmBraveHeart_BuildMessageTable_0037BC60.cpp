/*
 * EnmBraveHeart_BuildMessageTable -- SLUS_218.46, 0x0037BC60, 1240 bytes. Generated from the w3_register_new_vec3_obj pattern (10 items):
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
struct CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgGetPosition : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgGetPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgGetPosition();
};
struct CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgDamage : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgDamage();
};
struct CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgHitEventCollision : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgHitEventCollision(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgHitEventCollision();
};
struct CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgCanCatching : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgCanCatching(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgCanCatching();
};
struct CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgSetYouAreCatched : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgSetYouAreCatched(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgSetYouAreCatched();
};
struct CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgSetYouAreReleased : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgSetYouAreReleased(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgSetYouAreReleased();
};
struct CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgSetCatchingInfo : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgSetCatchingInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgSetCatchingInfo();
};
struct CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgGetDamageInfo : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgGetDamageInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgGetDamageInfo();
};
struct CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgIsFloating : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgIsFloating(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgIsFloating();
};
struct CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgNightMareEliteOrder : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgNightMareEliteOrder(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgNightMareEliteOrder();
};
extern "C" {
extern UnkVec3Arr D_00761000;
extern UnkVec3Arr D_00761010;
extern UnkVec3Arr D_00761020;
extern UnkVec3Arr D_00761030;
extern UnkVec3Arr D_00761040;
extern UnkVec3Arr D_00761050;
extern UnkVec3Arr D_00761060;
extern UnkVec3Arr D_00761070;
extern UnkVec3Arr D_00761080;
extern UnkVec3Arr D_00761090;
extern u8 D_007A9938[];
extern u8 D_007AD858[];
extern u8 D_007B8438[];
extern u8 D_007C79F8[];
extern u8 D_007C9E98[];
extern u8 D_007CAAE8[];
extern u8 D_007D3828[];
extern u8 D_007D38C8[];
extern u8 D_007D3A08[];
extern u8 D_007ECDF8[];
}
extern "C" void EnmBraveHeart_BuildMessageTable(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_007AD858);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgGetPosition(D_00761000));
    }
    {
        UnkKeyFromAddr k(D_007B8438);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgDamage(D_00761010));
    }
    {
        UnkKeyFromAddr k(D_007A9938);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgHitEventCollision(D_00761020));
    }
    {
        UnkKeyFromAddr k(D_007CAAE8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgCanCatching(D_00761030));
    }
    {
        UnkKeyFromAddr k(D_007D3A08);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgSetYouAreCatched(D_00761040));
    }
    {
        UnkKeyFromAddr k(D_007D3828);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgSetYouAreReleased(D_00761050));
    }
    {
        UnkKeyFromAddr k(D_007D38C8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgSetCatchingInfo(D_00761060));
    }
    {
        UnkKeyFromAddr k(D_007C79F8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgGetDamageInfo(D_00761070));
    }
    {
        UnkKeyFromAddr k(D_007C9E98);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgIsFloating(D_00761080));
    }
    {
        UnkKeyFromAddr k(D_007ECDF8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmBraveHeart_Message_MsgNightMareEliteOrder(D_00761090));
    }
}
/* EnmBraveHeart_BuildMessageTable was func_0037BC60 (address 0x0037BC60); evidence: analysis/naming/names.csv */
