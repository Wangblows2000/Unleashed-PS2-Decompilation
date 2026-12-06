/*
 * GimSonicBox_RegisterMessageHandlers -- SLUS_218.46, 0x00449D90, 640 bytes. Generated from the w3_register_new_vec3_obj pattern (5 items):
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
struct CMessageProcess_CMessageCallImp_GimSonicBox_Message_MsgDamage : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimSonicBox_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimSonicBox_Message_MsgDamage();
};
struct CMessageProcess_CMessageCallImp_GimSonicBox_Message_MsgGetHomingAttackPriority : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimSonicBox_Message_MsgGetHomingAttackPriority(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimSonicBox_Message_MsgGetHomingAttackPriority();
};
struct CMessageProcess_CMessageCallImp_GimSonicBox_Message_MsgGetHomingAttackPosition : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimSonicBox_Message_MsgGetHomingAttackPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimSonicBox_Message_MsgGetHomingAttackPosition();
};
struct CMessageProcess_CMessageCallImp_GimSonicBox_Message_MsgIsBrokenForecast : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimSonicBox_Message_MsgIsBrokenForecast(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimSonicBox_Message_MsgIsBrokenForecast();
};
struct CMessageProcess_CMessageCallImp_GimSonicBox_Message_MsgGetPosition : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_GimSonicBox_Message_MsgGetPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_GimSonicBox_Message_MsgGetPosition();
};
extern "C" {
extern UnkVec3Arr D_00765430;
extern UnkVec3Arr D_00765440;
extern UnkVec3Arr D_00765450;
extern UnkVec3Arr D_00765460;
extern UnkVec3Arr D_00765470;
extern u8 D_007AD858[];
extern u8 D_007B8438[];
extern u8 D_007BDDB8[];
extern u8 D_007BDE08[];
extern u8 D_007C5168[];
}
extern "C" void GimSonicBox_RegisterMessageHandlers(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_007B8438);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimSonicBox_Message_MsgDamage(D_00765430));
    }
    {
        UnkKeyFromAddr k(D_007BDDB8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimSonicBox_Message_MsgGetHomingAttackPriority(D_00765440));
    }
    {
        UnkKeyFromAddr k(D_007BDE08);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimSonicBox_Message_MsgGetHomingAttackPosition(D_00765450));
    }
    {
        UnkKeyFromAddr k(D_007C5168);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimSonicBox_Message_MsgIsBrokenForecast(D_00765460));
    }
    {
        UnkKeyFromAddr k(D_007AD858);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_GimSonicBox_Message_MsgGetPosition(D_00765470));
    }
}
/* GimSonicBox_RegisterMessageHandlers was func_00449D90 (address 0x00449D90); evidence: analysis/naming/names.csv */
