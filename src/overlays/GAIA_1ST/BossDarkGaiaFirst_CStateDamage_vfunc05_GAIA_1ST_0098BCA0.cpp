#include "common.h"
struct A {
    u8 unk0[0x1C];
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
    virtual void v26(f32 t, s32 a, s32 b, s32 c);
    virtual void v27();
    virtual s32 v28();
    virtual s32 v29();
};
extern "C" A* func_00164070(void* s);
extern "C" void func_0098A980(A* u, s32 a);
extern "C" void func_009853A0(A* u);
extern "C" void BossDarkGaiaFirst_CStateDamage_vfunc05_GAIA_1ST(void* s) {
    A* u = func_00164070(s);
    if (u->v29()) {
        *((u8*)u + 0x1030) = 0;
        func_0098A980(u, 0);
        func_009853A0(u);
    }
}
