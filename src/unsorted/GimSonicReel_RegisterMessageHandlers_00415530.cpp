/*
 * GimSonicReel_RegisterMessageHandlers -- SLUS_218.46, 0x00415530, 520 bytes. Generated from the w3_register_new_vec3_obj pattern (4 items):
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
struct CMessageProcess_CMessageCallImp_GimSonicReel_Message_MsgGetHomingAttackPriority : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimSonicReel_Message_MsgGetHomingAttackPriority(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimSonicReel_Message_MsgGetHomingAttackPriority();
};
struct CMessageProcess_CMessageCallImp_GimSonicReel_Message_MsgGetHomingAttackPosition : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimSonicReel_Message_MsgGetHomingAttackPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimSonicReel_Message_MsgGetHomingAttackPosition();
};
struct CMessageProcess_CMessageCallImp_GimSonicReel_Message_MsgGetExternalTakeOnInfo : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimSonicReel_Message_MsgGetExternalTakeOnInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimSonicReel_Message_MsgGetExternalTakeOnInfo();
};
struct CMessageProcess_CMessageCallImp_GimSonicReel_Message_MsgExternalTakeExit : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimSonicReel_Message_MsgExternalTakeExit(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimSonicReel_Message_MsgExternalTakeExit();
};
extern "C" {
extern UnkVec3Arr D_00763C28;
extern UnkVec3Arr D_00763C38;
extern UnkVec3Arr D_00763C48;
extern UnkVec3Arr D_00763C58;
extern u8 D_007B1E28[];
extern u8 D_007BDDB8[];
extern u8 D_007BDE08[];
extern u8 D_007D4A18[];
}
extern "C" void GimSonicReel_RegisterMessageHandlers(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_007BDDB8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimSonicReel_Message_MsgGetHomingAttackPriority(D_00763C28));
    }
    {
        UnkKeyFromAddr k(D_007BDE08);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimSonicReel_Message_MsgGetHomingAttackPosition(D_00763C38));
    }
    {
        UnkKeyFromAddr k(D_007D4A18);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimSonicReel_Message_MsgGetExternalTakeOnInfo(D_00763C48));
    }
    {
        UnkKeyFromAddr k(D_007B1E28);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimSonicReel_Message_MsgExternalTakeExit(D_00763C58));
    }
}
/* GimSonicReel_RegisterMessageHandlers was func_00415530 (address 0x00415530); evidence: analysis/naming/names.csv */
