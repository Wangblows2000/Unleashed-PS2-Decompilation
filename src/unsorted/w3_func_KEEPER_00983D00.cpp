/*
 * func_00983D00 -- PS2ROOT/BIN/KEEPER.BIN, 0x00983D00, 1000 bytes. Generated from the w3_register_new_vec3_obj pattern (8 items):
 * per item, func_0010C250(list, key, new C_<vt>(D_<vec>)); key built from an address through a one-word key object
 * (sign-extended to long); C_<vt> derives from CMessageProcess_MessageCallBase_KEEPER (inline empty constructor), takes a 3-float vector by
 * value into x/y/z and clears the byte at +0x10. First argument unused. Names unknown (address-based).
 */
#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct CMessageProcess_MessageCallBase_KEEPER {
    CMessageProcess_MessageCallBase_KEEPER() {}
    virtual ~CMessageProcess_MessageCallBase_KEEPER();
};
extern "C" void func_0010C250(void* list, long key, CMessageProcess_MessageCallBase_KEEPER* obj);
struct CMessageProcess_CMessageCallImp_BossDarkGaiaThonic_Message_MsgDamage : CMessageProcess_MessageCallBase_KEEPER {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossDarkGaiaThonic_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossDarkGaiaThonic_Message_MsgDamage();
};
struct CMessageProcess_CMessageCallImp_BossDarkGaiaThonic_Message_MsgHitEventCollision : CMessageProcess_MessageCallBase_KEEPER {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossDarkGaiaThonic_Message_MsgHitEventCollision(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossDarkGaiaThonic_Message_MsgHitEventCollision();
};
struct CMessageProcess_CMessageCallImp_BossDarkGaiaThonic_Message_MsgPlayActorMotion : CMessageProcess_MessageCallBase_KEEPER {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossDarkGaiaThonic_Message_MsgPlayActorMotion(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossDarkGaiaThonic_Message_MsgPlayActorMotion();
};
struct C_0086FC20 : CMessageProcess_MessageCallBase_KEEPER {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086FC20(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086FC20();
};
struct C_0086FC10 : CMessageProcess_MessageCallBase_KEEPER {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    C_0086FC10(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~C_0086FC10();
};
struct CMessageProcess_CMessageCallImp_BossDarkGaiaThonic_Message_MsgGetPosition : CMessageProcess_MessageCallBase_KEEPER {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossDarkGaiaThonic_Message_MsgGetPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossDarkGaiaThonic_Message_MsgGetPosition();
};
struct CMessageProcess_CMessageCallImp_BossDarkGaiaThonic_Message_MsgGetVariable : CMessageProcess_MessageCallBase_KEEPER {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossDarkGaiaThonic_Message_MsgGetVariable(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossDarkGaiaThonic_Message_MsgGetVariable();
};
struct CMessageProcess_CMessageCallImp_BossDarkGaiaThonic_Message_MsgPlayActorMotionCheck : CMessageProcess_MessageCallBase_KEEPER {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossDarkGaiaThonic_Message_MsgPlayActorMotionCheck(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossDarkGaiaThonic_Message_MsgPlayActorMotionCheck();
};
extern "C" {
extern UnkVec3Arr D_0099D400;
extern UnkVec3Arr D_0099D410;
extern UnkVec3Arr D_0099D420;
extern UnkVec3Arr D_0099D430;
extern UnkVec3Arr D_0099D440;
extern UnkVec3Arr D_0099D450;
extern UnkVec3Arr D_0099D460;
extern UnkVec3Arr D_0099D470;
extern u8 D_0099E018[];
extern u8 D_0099E058[];
extern u8 D_0099E098[];
extern u8 D_0099E0D8[];
extern u8 D_0099E148[];
extern u8 D_0099E188[];
extern u8 D_0099E1C8[];
extern u8 D_0099E218[];
}
extern "C" void func_00983D00(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_0099E018);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossDarkGaiaThonic_Message_MsgDamage(D_0099D400));
    }
    {
        UnkKeyFromAddr k(D_0099E058);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossDarkGaiaThonic_Message_MsgHitEventCollision(D_0099D410));
    }
    {
        UnkKeyFromAddr k(D_0099E098);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossDarkGaiaThonic_Message_MsgPlayActorMotion(D_0099D420));
    }
    {
        UnkKeyFromAddr k(D_0099E0D8);
        func_0010C250(list, k.v, new C_0086FC20(D_0099D430));
    }
    {
        UnkKeyFromAddr k(D_0099E148);
        func_0010C250(list, k.v, new C_0086FC10(D_0099D440));
    }
    {
        UnkKeyFromAddr k(D_0099E188);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossDarkGaiaThonic_Message_MsgGetPosition(D_0099D450));
    }
    {
        UnkKeyFromAddr k(D_0099E1C8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossDarkGaiaThonic_Message_MsgGetVariable(D_0099D460));
    }
    {
        UnkKeyFromAddr k(D_0099E218);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossDarkGaiaThonic_Message_MsgPlayActorMotionCheck(D_0099D470));
    }
}
