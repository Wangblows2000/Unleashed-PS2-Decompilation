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
struct T { u8 p0[0x5C]; s32 unk5C; s32 unk60; };
extern "C" A* func_00164070(T* s);
extern "C" void func_00994690(void* p, s32 a, f32 b);
extern "C" void BossEggDragoon_CState_Excite_vfunc04_DRAGOON(T* s) {
    A* u = func_00164070(s);
    s->unk5C = 0;
    s->unk60 = 0;
    func_00994690(*(void**)((u8*)u + 0x998), 0, 0.0f);
    *(s32*)((u8*)u + 0xF24) = 0;
    u->v26(0.2f, 0x1F, 0, 0);
}
