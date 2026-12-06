/*
 * func_00995B30 -- PS2ROOT/BIN/MORAY.BIN, 0x00995B30, 1000 bytes. Generated from the w3_register_new_vec3_obj pattern (8 items):
 * per item, func_0010C250(list, key, new C_<vt>(D_<vec>)); key built from an address through a one-word key object
 * (sign-extended to long); C_<vt> derives from CMessageProcess_MessageCallBase_MORAY (inline empty constructor), takes a 3-float vector by
 * value into x/y/z and clears the byte at +0x10. First argument unused. Names unknown (address-based).
 */
#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct CMessageProcess_MessageCallBase_MORAY {
    CMessageProcess_MessageCallBase_MORAY() {}
    virtual ~CMessageProcess_MessageCallBase_MORAY();
};
extern "C" void func_0010C250(void* list, long key, CMessageProcess_MessageCallBase_MORAY* obj);
struct CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgDamage : CMessageProcess_MessageCallBase_MORAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgDamage();
};
struct CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgGetDamageInfo : CMessageProcess_MessageCallBase_MORAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgGetDamageInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgGetDamageInfo();
};
struct CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgCanCatching : CMessageProcess_MessageCallBase_MORAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgCanCatching(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgCanCatching();
};
struct CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgGetPosition : CMessageProcess_MessageCallBase_MORAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgGetPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgGetPosition();
};
struct CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgSetYouAreCatched : CMessageProcess_MessageCallBase_MORAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgSetYouAreCatched(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgSetYouAreCatched();
};
struct CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgSetCatchingInfo : CMessageProcess_MessageCallBase_MORAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgSetCatchingInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgSetCatchingInfo();
};
struct CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgSetYouAreReleased : CMessageProcess_MessageCallBase_MORAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgSetYouAreReleased(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgSetYouAreReleased();
};
struct CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgHitEventCollision : CMessageProcess_MessageCallBase_MORAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgHitEventCollision(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgHitEventCollision();
};
extern "C" {
extern UnkVec3Arr D_009A3488;
extern UnkVec3Arr D_009A3498;
extern UnkVec3Arr D_009A34A8;
extern UnkVec3Arr D_009A34B8;
extern UnkVec3Arr D_009A34C8;
extern UnkVec3Arr D_009A34D8;
extern UnkVec3Arr D_009A34E8;
extern UnkVec3Arr D_009A34F8;
extern u8 D_009A38A8[];
extern u8 D_009A38E8[];
extern u8 D_009A3958[];
extern u8 D_009A3998[];
extern u8 D_009A45A8[];
extern u8 D_009A45E8[];
extern u8 D_009A4628[];
extern u8 D_009A4668[];
}
extern "C" void func_00995B30(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_009A3998);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgDamage(D_009A3488));
    }
    {
        UnkKeyFromAddr k(D_009A38E8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgGetDamageInfo(D_009A3498));
    }
    {
        UnkKeyFromAddr k(D_009A45A8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgCanCatching(D_009A34A8));
    }
    {
        UnkKeyFromAddr k(D_009A38A8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgGetPosition(D_009A34B8));
    }
    {
        UnkKeyFromAddr k(D_009A45E8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgSetYouAreCatched(D_009A34C8));
    }
    {
        UnkKeyFromAddr k(D_009A4628);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgSetCatchingInfo(D_009A34D8));
    }
    {
        UnkKeyFromAddr k(D_009A4668);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgSetYouAreReleased(D_009A34E8));
    }
    {
        UnkKeyFromAddr k(D_009A3958);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossIceBomb_Message_MsgHitEventCollision(D_009A34F8));
    }
}
