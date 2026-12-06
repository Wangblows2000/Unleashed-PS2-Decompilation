#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct CMessageProcess_MessageCallBase_ENM_NIGH {
    CMessageProcess_MessageCallBase_ENM_NIGH() {}
    virtual ~CMessageProcess_MessageCallBase_ENM_NIGH();
};
extern "C" void func_0010C250(void* list, long key, CMessageProcess_MessageCallBase_ENM_NIGH* obj);
struct CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgGetPosition : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgGetPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgGetPosition();
};
struct CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgDamage : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgDamage();
};
struct CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgHitEventCollision : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgHitEventCollision(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgHitEventCollision();
};
struct CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgIsFloating : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgIsFloating(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgIsFloating();
};
struct CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgCanCatching : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgCanCatching(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgCanCatching();
};
struct CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgSetYouAreCatched : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgSetYouAreCatched(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgSetYouAreCatched();
};
struct CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgSetCatchingInfo : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgSetCatchingInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgSetCatchingInfo();
};
struct CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgSetYouEscaped : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgSetYouEscaped(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgSetYouEscaped();
};
struct CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgSetYouAreReleased : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgSetYouAreReleased(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgSetYouAreReleased();
};
struct CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgGetDamageInfo : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgGetDamageInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgGetDamageInfo();
};
struct CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgDead : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgDead(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgDead();
};
extern "C" {
extern UnkVec3Arr D_009723D0;
extern UnkVec3Arr D_009723E0;
extern UnkVec3Arr D_009723F0;
extern UnkVec3Arr D_00972400;
extern UnkVec3Arr D_00972410;
extern UnkVec3Arr D_00972420;
extern UnkVec3Arr D_00972430;
extern UnkVec3Arr D_00972440;
extern UnkVec3Arr D_00972450;
extern UnkVec3Arr D_00972460;
extern UnkVec3Arr D_00972470;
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
extern "C" void func_0095C6E0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_009729C8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgGetPosition(D_009723D0));
    }
    {
        UnkKeyFromAddr k(D_00972778);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgDamage(D_009723E0));
    }
    {
        UnkKeyFromAddr k(D_00972888);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgHitEventCollision(D_009723F0));
    }
    {
        UnkKeyFromAddr k(D_00972908);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgIsFloating(D_00972400));
    }
    {
        UnkKeyFromAddr k(D_00972988);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgCanCatching(D_00972410));
    }
    {
        UnkKeyFromAddr k(D_00972A08);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgSetYouAreCatched(D_00972420));
    }
    {
        UnkKeyFromAddr k(D_00972A88);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgSetCatchingInfo(D_00972430));
    }
    {
        UnkKeyFromAddr k(D_00972B98);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgSetYouEscaped(D_00972440));
    }
    {
        UnkKeyFromAddr k(D_00972A48);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgSetYouAreReleased(D_00972450));
    }
    {
        UnkKeyFromAddr k(D_00972AC8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgGetDamageInfo(D_00972460));
    }
    {
        UnkKeyFromAddr k(D_00972BD8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmReckLess_Message_MsgDead(D_00972470));
    }
}
