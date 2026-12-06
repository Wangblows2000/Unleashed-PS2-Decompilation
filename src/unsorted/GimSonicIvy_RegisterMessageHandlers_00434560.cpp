/*
 * GimSonicIvy_RegisterMessageHandlers -- SLUS_218.46, 0x00434560, 520 bytes. Generated from the w3_register_new_vec3_obj pattern (4 items):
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
struct CMessageProcess_CMessageCallImp_GimSonicIvy_Message_MsgGetExternalTakeOnInfo : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimSonicIvy_Message_MsgGetExternalTakeOnInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimSonicIvy_Message_MsgGetExternalTakeOnInfo();
};
struct CMessageProcess_CMessageCallImp_GimSonicIvy_Message_MsgExternalTakeExit : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimSonicIvy_Message_MsgExternalTakeExit(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimSonicIvy_Message_MsgExternalTakeExit();
};
struct CMessageProcess_CMessageCallImp_GimSonicIvy_Message_MsgExternalTakeAddVelocity : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimSonicIvy_Message_MsgExternalTakeAddVelocity(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimSonicIvy_Message_MsgExternalTakeAddVelocity();
};
struct CMessageProcess_CMessageCallImp_GimSonicIvy_Message_MsgExternalTakeGetVelocity : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimSonicIvy_Message_MsgExternalTakeGetVelocity(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimSonicIvy_Message_MsgExternalTakeGetVelocity();
};
extern "C" {
extern UnkVec3Arr D_00764CD0;
extern UnkVec3Arr D_00764CE0;
extern UnkVec3Arr D_00764CF0;
extern UnkVec3Arr D_00764D00;
extern u8 D_007B1E28[];
extern u8 D_007D4A18[];
extern u8 D_007F9B48[];
extern u8 D_007F9B98[];
}
extern "C" void GimSonicIvy_RegisterMessageHandlers(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_007D4A18);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimSonicIvy_Message_MsgGetExternalTakeOnInfo(D_00764CD0));
    }
    {
        UnkKeyFromAddr k(D_007B1E28);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimSonicIvy_Message_MsgExternalTakeExit(D_00764CE0));
    }
    {
        UnkKeyFromAddr k(D_007F9B48);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimSonicIvy_Message_MsgExternalTakeAddVelocity(D_00764CF0));
    }
    {
        UnkKeyFromAddr k(D_007F9B98);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimSonicIvy_Message_MsgExternalTakeGetVelocity(D_00764D00));
    }
}
/* GimSonicIvy_RegisterMessageHandlers was func_00434560 (address 0x00434560); evidence: analysis/naming/names.csv */
