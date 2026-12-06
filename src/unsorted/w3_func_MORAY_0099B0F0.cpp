/*
 * func_0099B0F0 -- PS2ROOT/BIN/MORAY.BIN, 0x0099B0F0, 520 bytes. Generated from the w3_register_new_vec3_obj pattern (4 items):
 * per item, func_0010C250(list, key, new C_<vt>(D_<vec>)); key built from an address through a one-word key object
 * (sign-extended to long); C_<vt> derives from CMessageProcess_MessageCallBase_MORAY (inline empty constructor), takes a 3-float vector by
 * value into x/y/z and clears the byte at +0x10. First argument unused. Names unknown (address-based).
 */
#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct CMessageProcess_MessageCallBase_MORAY {
    CMessageProcess_MessageCallBase_MORAY() {}
    virtual ~CMessageProcess_MessageCallBase_MORAY();
};
extern "C" void func_0010C250(void* list, long key, CMessageProcess_MessageCallBase_MORAY* obj);
struct CMessageProcess_CMessageCallImp_BossMorayBarrier_Message_MsgGetPosition : CMessageProcess_MessageCallBase_MORAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossMorayBarrier_Message_MsgGetPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossMorayBarrier_Message_MsgGetPosition();
};
struct CMessageProcess_CMessageCallImp_BossMorayBarrier_Message_MsgGetDamageInfo : CMessageProcess_MessageCallBase_MORAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossMorayBarrier_Message_MsgGetDamageInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossMorayBarrier_Message_MsgGetDamageInfo();
};
struct CMessageProcess_CMessageCallImp_BossMorayBarrier_Message_MsgDamage : CMessageProcess_MessageCallBase_MORAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossMorayBarrier_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossMorayBarrier_Message_MsgDamage();
};
struct CMessageProcess_CMessageCallImp_BossMorayBarrier_Message_MsgGetDamageSuccessInfo : CMessageProcess_MessageCallBase_MORAY {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_BossMorayBarrier_Message_MsgGetDamageSuccessInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_BossMorayBarrier_Message_MsgGetDamageSuccessInfo();
};
extern "C" {
extern UnkVec3Arr D_009A3578;
extern UnkVec3Arr D_009A3588;
extern UnkVec3Arr D_009A3598;
extern UnkVec3Arr D_009A35A8;
extern u8 D_009A38A8[];
extern u8 D_009A38E8[];
extern u8 D_009A3998[];
extern u8 D_009A39E8[];
}
extern "C" void func_0099B0F0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_009A38A8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossMorayBarrier_Message_MsgGetPosition(D_009A3578));
    }
    {
        UnkKeyFromAddr k(D_009A38E8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossMorayBarrier_Message_MsgGetDamageInfo(D_009A3588));
    }
    {
        UnkKeyFromAddr k(D_009A3998);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossMorayBarrier_Message_MsgDamage(D_009A3598));
    }
    {
        UnkKeyFromAddr k(D_009A39E8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_BossMorayBarrier_Message_MsgGetDamageSuccessInfo(D_009A35A8));
    }
}
