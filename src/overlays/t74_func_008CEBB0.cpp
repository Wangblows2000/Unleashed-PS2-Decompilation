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
struct CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgDamage : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgDamage();
};
struct CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgGetHomingAttackPriority : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgGetHomingAttackPriority(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgGetHomingAttackPriority();
};
struct CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgGetHomingAttackPosition : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgGetHomingAttackPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgGetHomingAttackPosition();
};
struct CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgHitEventCollision : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgHitEventCollision(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgHitEventCollision();
};
struct CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgDamageSuccess : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgDamageSuccess(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgDamageSuccess();
};
struct CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgIsFloating : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgIsFloating(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgIsFloating();
};
struct CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgCanAttack : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgCanAttack(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgCanAttack();
};
struct CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgCanCatching : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgCanCatching(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgCanCatching();
};
struct CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgGetPosition : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgGetPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgGetPosition();
};
struct CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgSetYouAreCatched : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgSetYouAreCatched(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgSetYouAreCatched();
};
struct CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgSetYouAreReleased : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgSetYouAreReleased(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgSetYouAreReleased();
};
struct CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgSetCatchingInfo : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgSetCatchingInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgSetCatchingInfo();
};
struct CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgGetDamageInfo : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgGetDamageInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgGetDamageInfo();
};
struct CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgGetDamageSuccessInfo : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgGetDamageSuccessInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgGetDamageSuccessInfo();
};
struct CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgNightMareEliteOrder : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgNightMareEliteOrder(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgNightMareEliteOrder();
};
struct CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgSetYouEscaped : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgSetYouEscaped(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgSetYouEscaped();
};
struct CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgDead : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgDead(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgDead();
};
extern "C" {
extern UnkVec3Arr D_00971880;
extern UnkVec3Arr D_00971890;
extern UnkVec3Arr D_009718A0;
extern UnkVec3Arr D_009718B0;
extern UnkVec3Arr D_009718C0;
extern UnkVec3Arr D_009718D0;
extern UnkVec3Arr D_009718E0;
extern UnkVec3Arr D_009718F0;
extern UnkVec3Arr D_00971900;
extern UnkVec3Arr D_00971910;
extern UnkVec3Arr D_00971920;
extern UnkVec3Arr D_00971930;
extern UnkVec3Arr D_00971940;
extern UnkVec3Arr D_00971950;
extern UnkVec3Arr D_00971960;
extern UnkVec3Arr D_00971970;
extern UnkVec3Arr D_00971980;
extern u8 D_00972778[];
extern u8 D_009727F8[];
extern u8 D_00972848[];
extern u8 D_00972888[];
extern u8 D_009728C8[];
extern u8 D_00972908[];
extern u8 D_00972948[];
extern u8 D_00972988[];
extern u8 D_009729C8[];
extern u8 D_00972A08[];
extern u8 D_00972A48[];
extern u8 D_00972A88[];
extern u8 D_00972AC8[];
extern u8 D_00972B18[];
extern u8 D_00972B58[];
extern u8 D_00972B98[];
extern u8 D_00972BD8[];
}
extern "C" void func_008CEBB0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_00972778);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgDamage(D_00971880));
    }
    {
        UnkKeyFromAddr k(D_009727F8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgGetHomingAttackPriority(D_00971890));
    }
    {
        UnkKeyFromAddr k(D_00972848);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgGetHomingAttackPosition(D_009718A0));
    }
    {
        UnkKeyFromAddr k(D_00972888);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgHitEventCollision(D_009718B0));
    }
    {
        UnkKeyFromAddr k(D_009728C8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgDamageSuccess(D_009718C0));
    }
    {
        UnkKeyFromAddr k(D_00972908);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgIsFloating(D_009718D0));
    }
    {
        UnkKeyFromAddr k(D_00972948);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgCanAttack(D_009718E0));
    }
    {
        UnkKeyFromAddr k(D_00972988);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgCanCatching(D_009718F0));
    }
    {
        UnkKeyFromAddr k(D_009729C8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgGetPosition(D_00971900));
    }
    {
        UnkKeyFromAddr k(D_00972A08);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgSetYouAreCatched(D_00971910));
    }
    {
        UnkKeyFromAddr k(D_00972A48);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgSetYouAreReleased(D_00971920));
    }
    {
        UnkKeyFromAddr k(D_00972A88);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgSetCatchingInfo(D_00971930));
    }
    {
        UnkKeyFromAddr k(D_00972AC8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgGetDamageInfo(D_00971940));
    }
    {
        UnkKeyFromAddr k(D_00972B18);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgGetDamageSuccessInfo(D_00971950));
    }
    {
        UnkKeyFromAddr k(D_00972B58);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgNightMareEliteOrder(D_00971960));
    }
    {
        UnkKeyFromAddr k(D_00972B98);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgSetYouEscaped(D_00971970));
    }
    {
        UnkKeyFromAddr k(D_00972BD8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmNightmare_Message_MsgDead(D_00971980));
    }
}
