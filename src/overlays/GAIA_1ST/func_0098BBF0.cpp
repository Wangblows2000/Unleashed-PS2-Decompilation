#include "common.h"
struct Q_B { u8 unk0[0x1c]; };
struct Q : Q_B {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26(s32 a, s32 b, s32 c, f32 d);
    u8 unk20[0x520 - 0x20]; u8 unk520[0xB10]; u8 unk1030c; u8 pad[0x1058 - 0x1031]; s32 unk1058;
};
extern "C" Q* func_00164070();
extern "C" void func_00985370(Q*, s32);
extern "C" void func_00985D40(Q*, s32, void*);
extern "C" void BossDarkGaiaFirst_CStateDamage_vfunc04_GAIA_1ST() {
    Q* q = func_00164070();
    q->unk1058 = -1;
    if (q->unk1030c == 1) {
        q->v26(3, 0, 0, 0.3f);
        func_00985370(q, 0);
    } else {
        q->v26(4, 0, 0, 0.3f);
        func_00985370(q, 1);
    }
    func_00985D40(q, 0xA, q->unk520);
}
