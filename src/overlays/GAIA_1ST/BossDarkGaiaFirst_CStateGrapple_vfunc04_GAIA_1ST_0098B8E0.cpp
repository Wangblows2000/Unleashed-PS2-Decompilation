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
struct T { u8 p0[0x5C]; s32 unk5C; s32 unk60; f32 unk64; u8 unk68; };
extern "C" A* func_00164070(T* s);
extern "C" s32 func_00985D40(A* u, s32 a, void* b);
extern "C" void BossDarkGaiaFirst_CStateGrapple_vfunc04_GAIA_1ST(T* s) {
    A* u = func_00164070(s);
    u->v26(0.2f, 5, 0, 0);
    s->unk68 = 0;
    s->unk60 = 0;
    s->unk64 = 2.0f;
    s->unk5C = func_00985D40(u, 4, (u8*)u + 0x520);
}
