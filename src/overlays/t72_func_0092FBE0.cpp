#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct C_00866670 {
    C_00866670() {}
    virtual ~C_00866670();
};
extern "C" void func_0010C250(void* list, long key, C_00866670* obj);
struct CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgGetPosition : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgGetPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgGetPosition();
};
struct CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgDamage : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgDamage();
};
struct CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgHitEventCollision : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgHitEventCollision(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgHitEventCollision();
};
struct CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgGetDamageInfo : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgGetDamageInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgGetDamageInfo();
};
struct CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgCanCatching : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgCanCatching(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgCanCatching();
};
struct CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgSetYouAreCatched : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgSetYouAreCatched(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgSetYouAreCatched();
};
struct CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgSetYouAreReleased : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgSetYouAreReleased(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgSetYouAreReleased();
};
struct CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgSetYouEscaped : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgSetYouEscaped(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgSetYouEscaped();
};
struct CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgSetCatchingInfo : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgSetCatchingInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgSetCatchingInfo();
};
struct CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgIsFloating : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgIsFloating(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgIsFloating();
};
struct CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgDead : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgDead(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgDead();
};
extern "C" {
extern UnkVec3Arr D_00972048;
extern UnkVec3Arr D_00972058;
extern UnkVec3Arr D_00972068;
extern UnkVec3Arr D_00972078;
extern UnkVec3Arr D_00972088;
extern UnkVec3Arr D_00972098;
extern UnkVec3Arr D_009720A8;
extern UnkVec3Arr D_009720B8;
extern UnkVec3Arr D_009720C8;
extern UnkVec3Arr D_009720D8;
extern UnkVec3Arr D_009720E8;
extern u8 D_00972778[];
extern u8 D_00972888[];
extern u8 D_00972908[];
extern u8 D_00972988[];
extern u8 D_009729C8[];
extern u8 D_00972A08[];
extern u8 D_00972A48[];
extern u8 D_00972A88[];
extern u8 D_00972AC8[];
extern u8 D_00972B98[];
extern u8 D_00972BD8[];
}
extern "C" void func_0092FBE0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_009729C8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgGetPosition(D_00972048));
    }
    {
        UnkKeyFromAddr k(D_00972778);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgDamage(D_00972058));
    }
    {
        UnkKeyFromAddr k(D_00972888);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgHitEventCollision(D_00972068));
    }
    {
        UnkKeyFromAddr k(D_00972AC8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgGetDamageInfo(D_00972078));
    }
    {
        UnkKeyFromAddr k(D_00972988);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgCanCatching(D_00972088));
    }
    {
        UnkKeyFromAddr k(D_00972A08);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgSetYouAreCatched(D_00972098));
    }
    {
        UnkKeyFromAddr k(D_00972A48);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgSetYouAreReleased(D_009720A8));
    }
    {
        UnkKeyFromAddr k(D_00972B98);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgSetYouEscaped(D_009720B8));
    }
    {
        UnkKeyFromAddr k(D_00972A88);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgSetCatchingInfo(D_009720C8));
    }
    {
        UnkKeyFromAddr k(D_00972908);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgIsFloating(D_009720D8));
    }
    {
        UnkKeyFromAddr k(D_00972BD8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmThunderMaster_Message_MsgDead(D_009720E8));
    }
}
