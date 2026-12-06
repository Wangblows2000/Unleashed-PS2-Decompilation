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
struct CMessageProcess_CMessageCallImp_EnmDarkFloatNormal_Message_MsgGetPosition : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmDarkFloatNormal_Message_MsgGetPosition(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmDarkFloatNormal_Message_MsgGetPosition();
};
struct CMessageProcess_CMessageCallImp_EnmDarkFloatNormal_Message_MsgDamage : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmDarkFloatNormal_Message_MsgDamage(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmDarkFloatNormal_Message_MsgDamage();
};
struct CMessageProcess_CMessageCallImp_EnmDarkFloatNormal_Message_MsgGetCatchedRigidBody : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmDarkFloatNormal_Message_MsgGetCatchedRigidBody(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmDarkFloatNormal_Message_MsgGetCatchedRigidBody();
};
struct CMessageProcess_CMessageCallImp_EnmDarkFloatNormal_Message_MsgCatchBarStatus : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmDarkFloatNormal_Message_MsgCatchBarStatus(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmDarkFloatNormal_Message_MsgCatchBarStatus();
};
struct CMessageProcess_CMessageCallImp_EnmDarkFloatNormal_Message_MsgCanCatching : CMessageProcess_MessageCallBase_ENM_NIGH {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_EnmDarkFloatNormal_Message_MsgCanCatching(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(0) {}
    virtual ~CMessageProcess_CMessageCallImp_EnmDarkFloatNormal_Message_MsgCanCatching();
};
extern "C" {
extern UnkVec3Arr D_00971BD8;
extern UnkVec3Arr D_00971BE8;
extern UnkVec3Arr D_00971BF8;
extern UnkVec3Arr D_00971C08;
extern UnkVec3Arr D_00971C18;
extern u8 D_00972778[];
extern u8 D_00972988[];
extern u8 D_009729C8[];
extern u8 D_00974A38[];
extern u8 D_00974A78[];
}
extern "C" void func_00904420(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_009729C8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmDarkFloatNormal_Message_MsgGetPosition(D_00971BD8));
    }
    {
        UnkKeyFromAddr k(D_00972778);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmDarkFloatNormal_Message_MsgDamage(D_00971BE8));
    }
    {
        UnkKeyFromAddr k(D_00974A38);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmDarkFloatNormal_Message_MsgGetCatchedRigidBody(D_00971BF8));
    }
    {
        UnkKeyFromAddr k(D_00974A78);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmDarkFloatNormal_Message_MsgCatchBarStatus(D_00971C08));
    }
    {
        UnkKeyFromAddr k(D_00972988);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_EnmDarkFloatNormal_Message_MsgCanCatching(D_00971C18));
    }
}
