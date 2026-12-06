// Family template: three consecutive registrations func_0010C250(list, key, new C_<vt>(D_<vec>)) as in
// w3_register_new_vec3_obj (base class CMessageProcess_MessageCallBase and registration function fixed): per item k the key comes
// from an address (one-word key object, sign-extended to long) and C_<vt> (size 0x18) takes a 3-float vector by
// value into x/y/z and sets the byte at +0x10 to 1. Items: (00850840, 0075D2C0, 007A9938), (00850830, 0075D2D0, 007BE4C8), (00850820, 0075D2E0, 007BE418)
// = (vtable, vector, key address). First argument unused. Names unknown.
// SYMBOL: CObjForwardPath_BuildMessageTable
#include "common.h"
#ifndef DEF_W3_UNKVEC3_ARR
#define DEF_W3_UNKVEC3_ARR
struct UnkVec3Arr { f32 v[3]; };
struct UnkKeyFromAddr {
    s32 v;
    UnkKeyFromAddr(const void* p) : v((s32)p) {}
};
#endif
#ifndef DEF_C_0084A930
#define DEF_C_0084A930
struct CMessageProcess_MessageCallBase {
    CMessageProcess_MessageCallBase() {}
    virtual ~CMessageProcess_MessageCallBase();
};
extern "C" void func_0010C250(void* list, long key, CMessageProcess_MessageCallBase* obj);
#endif
#ifndef DEF_C_00850840
#define DEF_C_00850840
struct CMessageProcess_CMessageCallImp_CObjForwardPath_Message_MsgHitEventCollision : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_CObjForwardPath_Message_MsgHitEventCollision(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~CMessageProcess_CMessageCallImp_CObjForwardPath_Message_MsgHitEventCollision();
};
#endif
extern "C" {
extern UnkVec3Arr D_0075D2C0;
extern u8 D_007A9938[];
}
#ifndef DEF_C_00850830
#define DEF_C_00850830
struct CMessageProcess_CMessageCallImp_CObjForwardPath_Message_MsgGetForwardPathController : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_CObjForwardPath_Message_MsgGetForwardPathController(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~CMessageProcess_CMessageCallImp_CObjForwardPath_Message_MsgGetForwardPathController();
};
#endif
extern "C" {
extern UnkVec3Arr D_0075D2D0;
extern u8 D_007BE4C8[];
}
#ifndef DEF_C_00850820
#define DEF_C_00850820
struct CMessageProcess_CMessageCallImp_CObjForwardPath_Message_MsgGetForwardPathIsWallWalk : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_CObjForwardPath_Message_MsgGetForwardPathIsWallWalk(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~CMessageProcess_CMessageCallImp_CObjForwardPath_Message_MsgGetForwardPathIsWallWalk();
};
#endif
extern "C" {
extern UnkVec3Arr D_0075D2E0;
extern u8 D_007BE418[];
}
extern "C" void CObjForwardPath_BuildMessageTable(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_007A9938);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_CObjForwardPath_Message_MsgHitEventCollision(D_0075D2C0));
    }
    {
        UnkKeyFromAddr k(D_007BE4C8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_CObjForwardPath_Message_MsgGetForwardPathController(D_0075D2D0));
    }
    {
        UnkKeyFromAddr k(D_007BE418);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_CObjForwardPath_Message_MsgGetForwardPathIsWallWalk(D_0075D2E0));
    }
}
/* CObjForwardPath_BuildMessageTable was func_0022E8C0 (address 0x0022E8C0); evidence: analysis/naming/names.csv */
