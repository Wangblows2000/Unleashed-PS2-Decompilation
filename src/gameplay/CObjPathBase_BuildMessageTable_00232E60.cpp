// Family template: three consecutive registrations func_0010C250(list, key, new C_<vt>(D_<vec>)) as in
// w3_register_new_vec3_obj (base class CMessageProcess_MessageCallBase and registration function fixed): per item k the key comes
// from an address (one-word key object, sign-extended to long) and C_<vt> (size 0x18) takes a 3-float vector by
// value into x/y/z and sets the byte at +0x10 to 1. Items: (00850B50, 0075D330, 007B1CD8), (00850B40, 0075D340, 007C6BF8), (00850B30, 0075D350, 007BE578)
// = (vtable, vector, key address). First argument unused. Names unknown.
// SYMBOL: CObjPathBase_BuildMessageTable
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
#ifndef DEF_C_00850B50
#define DEF_C_00850B50
struct CMessageProcess_CMessageCallImp_CObjPathBase_Message_MsgGetPathDistance : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_CObjPathBase_Message_MsgGetPathDistance(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~CMessageProcess_CMessageCallImp_CObjPathBase_Message_MsgGetPathDistance();
};
#endif
extern "C" {
extern UnkVec3Arr D_0075D330;
extern u8 D_007B1CD8[];
}
#ifndef DEF_C_00850B40
#define DEF_C_00850B40
struct CMessageProcess_CMessageCallImp_CObjPathBase_Message_MsgGetPathController : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_CObjPathBase_Message_MsgGetPathController(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~CMessageProcess_CMessageCallImp_CObjPathBase_Message_MsgGetPathController();
};
#endif
extern "C" {
extern UnkVec3Arr D_0075D340;
extern u8 D_007C6BF8[];
}
#ifndef DEF_C_00850B30
#define DEF_C_00850B30
struct CMessageProcess_CMessageCallImp_CObjPathBase_Message_MsgGetPathContainerAndIndex : CMessageProcess_MessageCallBase {
    f32 x, y, z;
    u8 unk10;
    u8 pad[7];
    CMessageProcess_CMessageCallImp_CObjPathBase_Message_MsgGetPathContainerAndIndex(UnkVec3Arr v) : x(v.v[0]), y(v.v[1]), z(v.v[2]), unk10(1) {}
    virtual ~CMessageProcess_CMessageCallImp_CObjPathBase_Message_MsgGetPathContainerAndIndex();
};
#endif
extern "C" {
extern UnkVec3Arr D_0075D350;
extern u8 D_007BE578[];
}
extern "C" void CObjPathBase_BuildMessageTable(void* self, void* list) {
    {
        UnkKeyFromAddr k(D_007B1CD8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_CObjPathBase_Message_MsgGetPathDistance(D_0075D330));
    }
    {
        UnkKeyFromAddr k(D_007C6BF8);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_CObjPathBase_Message_MsgGetPathController(D_0075D340));
    }
    {
        UnkKeyFromAddr k(D_007BE578);
        func_0010C250(list, k.v, new CMessageProcess_CMessageCallImp_CObjPathBase_Message_MsgGetPathContainerAndIndex(D_0075D350));
    }
}
/* CObjPathBase_BuildMessageTable was func_00232E60 (address 0x00232E60); evidence: analysis/naming/names.csv */
