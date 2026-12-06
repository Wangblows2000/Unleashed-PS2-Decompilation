/*
 * func_0093EA00 -- PS2ROOT/BIN/ENM_NIGH.BIN, 0x0093EA00, 1360 bytes. Generated from the w3_register_new_vec3_obj pattern (11 items):
 * per item, func_0010C250(list, key, new C_<vt>(D_<vec>)); key built from an address through a one-word key object
 * (sign-extended to long); C_<vt> derives from CMessageProcess_MessageCallBase_ENM_NIGH (inline empty constructor), takes a 3-float vector by
 * value into x/y/z and clears the byte at +0x10. First argument unused. Names unknown (address-based).
 */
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
struct CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgDamage : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgDamage();
};
struct CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgDead : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgDead(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgDead();
};
struct CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgGetDamageSuccessInfo : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgGetDamageSuccessInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgGetDamageSuccessInfo();
};
struct CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgGetPosition : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgGetPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgGetPosition();
};
struct CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgGetHomingAttackPriority : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgGetHomingAttackPriority(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgGetHomingAttackPriority();
};
struct CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgGetHomingAttackPosition : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgGetHomingAttackPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgGetHomingAttackPosition();
};
struct CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgCanCatching : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgCanCatching(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgCanCatching();
};
struct CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgSetYouAreCatched : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgSetYouAreCatched(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgSetYouAreCatched();
};
struct CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgSetYouAreReleased : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgSetYouAreReleased(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgSetYouAreReleased();
};
struct CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgSetCatchingInfo : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgSetCatchingInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgSetCatchingInfo();
};
struct CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgIsFloating : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgIsFloating(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgIsFloating();
};
extern "C" {
extern UnkVec3Arr D_009722A0;
extern UnkVec3Arr D_009722B0;
extern UnkVec3Arr D_009722C0;
extern UnkVec3Arr D_009722D0;
extern UnkVec3Arr D_009722E0;
extern UnkVec3Arr D_009722F0;
extern UnkVec3Arr D_00972300;
extern UnkVec3Arr D_00972310;
extern UnkVec3Arr D_00972320;
extern UnkVec3Arr D_00972330;
extern UnkVec3Arr D_00972340;
extern u8 D_00972778[];
extern u8 D_009727F8[];
extern u8 D_00972848[];
extern u8 D_00972908[];
extern u8 D_00972988[];
extern u8 D_009729C8[];
extern u8 D_00972A08[];
extern u8 D_00972A48[];
extern u8 D_00972A88[];
extern u8 D_00972B18[];
extern u8 D_00972BD8[];
}
extern "C" void func_0093EA00(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_00972778);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgDamage(D_009722A0));
    }
    {
        UnkKeyFromAddr k(D_00972BD8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgDead(D_009722B0));
    }
    {
        UnkKeyFromAddr k(D_00972B18);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgGetDamageSuccessInfo(D_009722C0));
    }
    {
        UnkKeyFromAddr k(D_009729C8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgGetPosition(D_009722D0));
    }
    {
        UnkKeyFromAddr k(D_009727F8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgGetHomingAttackPriority(D_009722E0));
    }
    {
        UnkKeyFromAddr k(D_00972848);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgGetHomingAttackPosition(D_009722F0));
    }
    {
        UnkKeyFromAddr k(D_00972988);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgCanCatching(D_00972300));
    }
    {
        UnkKeyFromAddr k(D_00972A08);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgSetYouAreCatched(D_00972310));
    }
    {
        UnkKeyFromAddr k(D_00972A48);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgSetYouAreReleased(D_00972320));
    }
    {
        UnkKeyFromAddr k(D_00972A88);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgSetCatchingInfo(D_00972330));
    }
    {
        UnkKeyFromAddr k(D_00972908);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmEggTyphoonNight_Message_MsgIsFloating(D_00972340));
    }
}
