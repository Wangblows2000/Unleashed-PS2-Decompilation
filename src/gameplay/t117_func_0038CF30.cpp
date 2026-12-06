#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" u8* D_008730B0;
extern "C" s8 D_008730B4;
extern "C" u8 D_00880E70[];
extern "C" u8 D_00890DA0[];
extern "C" void MovieManager_Construct(void*);
extern "C" void MovieManager_Destruct(void*);
inline u8* instA() {
    if (!D_008730B0) {
        if (!D_008730B4) {
            MovieManager_Construct(D_00880E70);
            __register_global_object(D_00880E70, (void*)MovieManager_Destruct, D_00890DA0);
            D_008730B4 = 1;
        }
        D_008730B0 = D_00880E70;
    }
    return D_008730B0;
}
class CVector;
extern "C" void func_001F94C0(CVector*);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    virtual ~CVector() {}
};
class CMessage {
public:
    s32 m0;
    s32 m4;
    s32 m8;
    CMessage() : m0(0) {}
    virtual ~CMessage() {}
};
class Message_MsgGetGroundInfo : public CMessage {
public:
    CVector v;
    s32 m20;
    u8 flag;
    Message_MsgGetGroundInfo() {}
    virtual ~Message_MsgGetGroundInfo() {}
};
class UnkVirt_0038CF30 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(CMessage*);
};
struct G { char pad0[0x798]; s32 m798; char pad79C[0x7E8 - 0x79C]; void* m7E8; };
extern "C" G* D_00872CE8;
extern "C" s32 D_0087F7CC[];
extern "C" s32 D_0087275C;
extern "C" s32 D_00873404;
extern "C" char* D_00872F48;
extern "C" s32 func_000F0130(G*, s32);
extern "C" void func_000EFA30(G*, s32);
extern "C" void func_000D6710(s32);
extern "C" void func_000D6700(void*);
extern "C" s32 func_000F0150(G*, s32);
extern "C" void func_000E5580(void*, s32);
extern "C" void func_00324900(s32);
extern "C" void func_003249B0(s32);
extern "C" UnkVirt_0038CF30* func_001ED790(char*, s32, s32);
struct P { s32 m0; s32 m4; };
extern "C" s32 func_0038CF30(void* self, P* p) {
    switch (p->m4) {
    case 0: {
        if (func_000F0130(D_00872CE8, 0)) return 0;
        func_000EFA30(D_00872CE8, 1);
        func_000D6710(1);
        G* g = D_00872CE8;
        if (g->m7E8) {
            func_000D6700(g->m7E8);
            g->m7E8 = 0;
        }
        break;
    }
    case 1:
        if (*instA()) return 0;
        func_000EFA30(D_00872CE8, 0);
        func_000D6710(0);
        break;
    case 2:
        if (!func_000F0150(D_00872CE8, D_0087F7CC[0])) return 0;
        if (D_00872CE8->m798 != 7) return 0;
        break;
    case 3:
        func_000E5580(self, 0);
        func_00324900(3);
        D_0087275C = 0;
        break;
    case 4:
        D_0087275C = 1;
        func_003249B0(3);
        func_000E5580(self, 1);
        break;
    case 5:
        Message_MsgGetGroundInfo v;
        func_001ED790(D_00872F48, 0, 0)->v50(&v);
        if (!v.flag) return 0;
        break;
    case 6:
        D_00873404 = p->m0;
        break;
    }
    return 1;
}
