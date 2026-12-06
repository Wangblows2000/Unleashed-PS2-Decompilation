/*
 * func_00983CB0 -- PS2ROOT/BIN/PHOENIX.BIN, 0x00983CB0, 400 bytes. Generated from the w3_register_new_vec3_obj pattern (3 items):
 * per item, func_0010C250(list, key, new C_<vt>(D_<vec>)); key built from an address through a one-word key object
 * (sign-extended to long); C_<vt> derives from CMessageProcess_MessageCallBase_PHOENIX (inline empty constructor), takes a 3-float vector by
 * value into x/y/z and clears the byte at +0x10. First argument unused. Names unknown (address-based).
 */
#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct CMessageProcess_MessageCallBase_PHOENIX {
    CMessageProcess_MessageCallBase_PHOENIX() {}
    virtual ~CMessageProcess_MessageCallBase_PHOENIX();
};
extern "C" void func_0010C250(void* list, long key, CMessageProcess_MessageCallBase_PHOENIX* obj);
struct C_0086BAB0 : CMessageProcess_MessageCallBase_PHOENIX {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086BAB0(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086BAB0();
};
struct CMessageProcess_CMessageCallImp_BossHomingFeather_Message_MsgGetDamageInfo : CMessageProcess_MessageCallBase_PHOENIX {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossHomingFeather_Message_MsgGetDamageInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossHomingFeather_Message_MsgGetDamageInfo();
};
struct CMessageProcess_CMessageCallImp_BossHomingFeather_Message_MsgGetAttackerPosition : CMessageProcess_MessageCallBase_PHOENIX {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossHomingFeather_Message_MsgGetAttackerPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossHomingFeather_Message_MsgGetAttackerPosition();
};
extern "C" {
extern UnkVec3Arr D_0099D100;
extern UnkVec3Arr D_0099D110;
extern UnkVec3Arr D_0099D120;
extern u8 D_0099E088[];
extern u8 D_0099E0F8[];
extern u8 D_0099E138[];
}
extern "C" void func_00983CB0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_0099E088);
        func_0010C250(list, k.v, new C_0086BAB0(D_0099D100));
    }
    {
        UnkKeyFromAddr k(D_0099E0F8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossHomingFeather_Message_MsgGetDamageInfo(D_0099D110));
    }
    {
        UnkKeyFromAddr k(D_0099E138);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossHomingFeather_Message_MsgGetAttackerPosition(D_0099D120));
    }
}
