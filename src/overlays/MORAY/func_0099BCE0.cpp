#include "common.h"
struct A {
    u8 unk0[0x1C];
    virtual void v0();
    virtual f32 v1();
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
struct T : A {
    u8 p0[0x238 - 0x20];
    f32 unk238;
};
struct T0 { u8 p0[4]; u16 unk4; };
extern "C" void func_0099BCE0(T* s) {
    s->unk238 -= s->v1();
    if (s->unk238 <= 0.0f) {
        s->unk238 = 0.0f;
        ((T0*)s)->unk4 |= 1;
    }
}
