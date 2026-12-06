#include "common.h"
struct Mgr1_0098EFC0 { u8 on; u8 pad[7]; void* impl; };
extern "C" {
extern Mgr1_0098EFC0* D_00873264;
extern s8 D_008743D0;
extern u8 D_0099FDB0[];
extern u8 D_0099FD98[];
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002C1A00(void* m, s32 a, s32 b);
}
inline Mgr1_0098EFC0* GetMgr1_0098EFC0() {
    if (!D_00873264) {
        if (!D_008743D0) {
            func_002C2510(D_0099FDB0);
            func_00539F80(D_0099FDB0, (void*)func_002C2570, D_0099FD98);
            D_008743D0 = 1;
        }
        D_00873264 = (Mgr1_0098EFC0*)D_0099FDB0;
    }
    return D_00873264;
}
struct P_0098EFC0 { u8 u0[0xBC]; f32 uBC; };
class UnkVirt_0098EFC0 {
public:
    u8 p0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(s32, s32, s32, f32);
    u8 p20[0x994 - 0x20]; P_0098EFC0* u994;
    u8 p1[0xF64 - 0x998]; s32 uF64; u8 p2[0x1174 - 0xF68]; u8 u1174[4];
};
struct T_0098EFC0 { u8 u0[0x60]; P_0098EFC0* u60; s32 u64; };
extern "C" UnkVirt_0098EFC0* func_00164070(T_0098EFC0*);
extern "C" void func_00447FE0(P_0098EFC0*, s32, s32, f32);
extern "C" void func_00987A70(UnkVirt_0098EFC0*, s32);
extern "C" void func_00988E30(UnkVirt_0098EFC0*, void*, s32, s32);
extern "C" void func_0023B100(UnkVirt_0098EFC0*, s32, s32, s32);
extern "C" void BossEggLancer_CStateRockDamage_vfunc04_LANCER(T_0098EFC0* t) {
    UnkVirt_0098EFC0* u = func_00164070(t);
    t->u60 = u->u994;
    u->v26(0xD, 0, 0, 0.2f);
    func_00447FE0(t->u60, 9, 0, 0.0f);
    t->u60->uBC = 10.0f;
    func_00987A70(u, 2);
    func_00988E30(u, u->u1174, 0, 0);
    Mgr1_0098EFC0* m = GetMgr1_0098EFC0();
    if (m && m->on && m->impl) func_002C1A00(m->impl, 5, 6);
    t->u64 = 0;
    func_0023B100(u, 1, u->uF64, 0);
}
