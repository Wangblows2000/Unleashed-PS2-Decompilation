#include "common.h"
// Small state machine driving a sound/voice object (TENTATIVE): gets the lazily constructed singleton
// D_00874A00 (guard D_00872C2C, pointer D_00873264), takes object ->+8->+0x1A8 and runs state self->+0x20.
class UnkVirt_002C6E70 {
public:
    char pad0[8];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual s32 v8(s32 a);
    virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16();
    virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(s32 a);
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(s32 a);
};
struct T85Sub_002C6E70 { char pad0[0x1A8]; UnkVirt_002C6E70* o; };
struct T85Mgr_002C6E70 { char pad0[8]; T85Sub_002C6E70* sub; };
extern "C" T85Mgr_002C6E70 D_00874A00;
extern "C" u8 D_00885A90[];
extern T85Mgr_002C6E70* D_00873264;
extern s8 D_00872C2C;
extern "C" void func_002C2510(T85Mgr_002C6E70* m);
extern "C" void func_002C2570(void);
extern "C" void func_00539F80(T85Mgr_002C6E70* m, void (*d)(void), void* b);
struct T85Self_002C6E70 { char pad0[0x20]; s8 state; s8 b21; char pad22[2]; s32 id; char pad28[4]; s32 x2C; };
extern "C" void func_002C6E70(T85Self_002C6E70* self) {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(&D_00874A00);
            func_00539F80(&D_00874A00, func_002C2570, D_00885A90);
            D_00872C2C = 1;
        }
        D_00873264 = &D_00874A00;
    }
    UnkVirt_002C6E70* o = D_00873264->sub->o;
    switch (self->state) {
    case 0:
        break;
    case 1:
        if (o) o->v20(self->id);
        self->state = 2;
        break;
    case 2:
        if (o) {
            if (o->v8(self->id)) {
                self->x2C = -1;
                self->b21 = -1;
                self->state = 0;
            }
        }
        break;
    }
    if (o) o->v25(self->id);
}
