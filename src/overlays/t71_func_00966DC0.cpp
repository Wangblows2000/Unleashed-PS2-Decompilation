#include "common.h"
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
struct C_00866670 {
    C_00866670() {}
    virtual ~C_00866670();
};
extern "C" void func_0010C250(void* list, long key, C_00866670* obj);
struct CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgGetPosition : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgGetPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgGetPosition();
};
struct CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgDamage : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgDamage();
};
struct CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgIsFloating : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgIsFloating(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgIsFloating();
};
struct CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgCanCatching : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgCanCatching(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgCanCatching();
};
struct CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgSetYouAreCatched : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgSetYouAreCatched(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgSetYouAreCatched();
};
struct CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgSetCatchingInfo : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgSetCatchingInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgSetCatchingInfo();
};
struct CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgSetYouAreReleased : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgSetYouAreReleased(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgSetYouAreReleased();
};
struct CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgGetDamageInfo : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgGetDamageInfo(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgGetDamageInfo();
};
struct CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgDead : C_00866670 {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgDead(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgDead();
};
extern "C" {
extern UnkVec3Arr D_009724B0;
extern UnkVec3Arr D_009724C0;
extern UnkVec3Arr D_009724D0;
extern UnkVec3Arr D_009724E0;
extern UnkVec3Arr D_009724F0;
extern UnkVec3Arr D_00972500;
extern UnkVec3Arr D_00972510;
extern UnkVec3Arr D_00972520;
extern UnkVec3Arr D_00972530;
extern u8 D_009729C8[];
extern u8 D_00972778[];
extern u8 D_00972908[];
extern u8 D_00972988[];
extern u8 D_00972A08[];
extern u8 D_00972A88[];
extern u8 D_00972A48[];
extern u8 D_00972AC8[];
extern u8 D_00972BD8[];
}
extern "C" void func_00966DC0(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_009729C8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgGetPosition(D_009724B0));
    }
    {
        UnkKeyFromAddr k(D_00972778);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgDamage(D_009724C0));
    }
    {
        UnkKeyFromAddr k(D_00972908);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgIsFloating(D_009724D0));
    }
    {
        UnkKeyFromAddr k(D_00972988);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgCanCatching(D_009724E0));
    }
    {
        UnkKeyFromAddr k(D_00972A08);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgSetYouAreCatched(D_009724F0));
    }
    {
        UnkKeyFromAddr k(D_00972A88);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgSetCatchingInfo(D_00972500));
    }
    {
        UnkKeyFromAddr k(D_00972A48);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgSetYouAreReleased(D_00972510));
    }
    {
        UnkKeyFromAddr k(D_00972AC8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgGetDamageInfo(D_00972520));
    }
    {
        UnkKeyFromAddr k(D_00972BD8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmSpooky_Message_MsgDead(D_00972530));
    }
}
