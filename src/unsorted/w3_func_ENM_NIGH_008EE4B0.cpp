/*
 * func_008EE4B0 -- PS2ROOT/BIN/ENM_NIGH.BIN, 0x008EE4B0, 1000 bytes. Generated from the w3_register_new_vec3_obj pattern (8 items):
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
struct CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgGetPosition : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgGetPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgGetPosition();
};
struct CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgDamageSuccess : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgDamageSuccess(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgDamageSuccess();
};
struct CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgDamage : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgDamage();
};
struct CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgHitEventCollision : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgHitEventCollision(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgHitEventCollision();
};
struct CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgIsFloating : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgIsFloating(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgIsFloating();
};
struct CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgCanCatching : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgCanCatching(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgCanCatching();
};
struct CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgSetYouEscaped : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgSetYouEscaped(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgSetYouEscaped();
};
struct CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgGetDamageInfo : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgGetDamageInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgGetDamageInfo();
};
extern "C" {
extern UnkVec3Arr D_00971A60;
extern UnkVec3Arr D_00971A70;
extern UnkVec3Arr D_00971A80;
extern UnkVec3Arr D_00971A90;
extern UnkVec3Arr D_00971AA0;
extern UnkVec3Arr D_00971AB0;
extern UnkVec3Arr D_00971AC0;
extern UnkVec3Arr D_00971AD0;
extern u8 D_00972778[];
extern u8 D_00972888[];
extern u8 D_009728C8[];
extern u8 D_00972908[];
extern u8 D_00972988[];
extern u8 D_009729C8[];
extern u8 D_00972AC8[];
extern u8 D_00972B98[];
}
extern "C" void func_008EE4B0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_009729C8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgGetPosition(D_00971A60));
    }
    {
        UnkKeyFromAddr k(D_009728C8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgDamageSuccess(D_00971A70));
    }
    {
        UnkKeyFromAddr k(D_00972778);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgDamage(D_00971A80));
    }
    {
        UnkKeyFromAddr k(D_00972888);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgHitEventCollision(D_00971A90));
    }
    {
        UnkKeyFromAddr k(D_00972908);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgIsFloating(D_00971AA0));
    }
    {
        UnkKeyFromAddr k(D_00972988);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgCanCatching(D_00971AB0));
    }
    {
        UnkKeyFromAddr k(D_00972B98);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgSetYouEscaped(D_00971AC0));
    }
    {
        UnkKeyFromAddr k(D_00972AC8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmKillerBee_Message_MsgGetDamageInfo(D_00971AD0));
    }
}
