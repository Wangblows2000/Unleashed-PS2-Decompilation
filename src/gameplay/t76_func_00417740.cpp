#include "common.h"
class UnkVirt_00417740 {
public:
    char pad0[0x1C];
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
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual f32 v33();
};
class O : public UnkVirt_00417740 {
public:
    char pad20[0xE0 - 0x20];
    s32 nE0;
    char padE4[0x590 - 0xE4];
    s32 n590;
    s32 n594;
};
extern "C" u32 func_00680488();
extern "C" void func_0039C070(f32 f, s32 a);
extern "C" void func_00278600();
extern "C" void func_00417740(O* self, s32 v) {
    if (self->n590 != 0) {
        self->nE0 = v;
        self->v26();
        f32 f = self->v33();
        func_0039C070((f32)(func_00680488() % (u32)f), self->n594);
    } else {
        func_00278600();
    }
}
