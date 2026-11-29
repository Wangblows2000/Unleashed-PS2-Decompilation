#include "common.h"
class UnkVirtA_0028CA20 {
public:
    virtual void v0(); virtual void v1(); virtual void v2();
    virtual void v3(s32 a, void* p, s32 n);
    virtual void v4(s32 a, void* p, s32 n);
    virtual void v5();
    virtual void v6(void* p, s32 n);
    virtual void v7(s32 a, void* p, s32 n);
    virtual void v8();
    virtual void v9(void* p, s32 n);
};
class UnkVirtB_0028CA20 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(s32 a, void* p, s32 n);
    virtual void v5(s32 a, s32 b, void* p, s32 n);
    virtual void v6(s32 a, s32 b, void* p, s32 n);
};
struct S {
    s32 x0; s32 x4; s32 x8; char xC[8]; s32 x14; s32 x18; s32 x1C; s32 x20; s32 x24; s32 x28; s32 x2C; s32 x30;
    s32 x34[3]; s32 x40[3];
};
extern "C" UnkVirtA_0028CA20* func_0027F570();
extern "C" s32 func_00286520(void* p);
extern "C" UnkVirtB_0028CA20* func_002864C0(void* p);
extern "C" void func_0028CA20(S* s) {
    if (s->x8) {
        if (s->x4) {
            if (s->x30) func_0027F570()->v6(s->x40, 3);
            else func_0027F570()->v9(s->x40, 3);
        }
        if (func_00286520(s->xC)) {
            func_002864C0(s->xC)->v4(s->x14, s->x34, 3);
            func_002864C0(s->xC)->v6(s->x18, s->x1C, s->x34, 3);
            func_002864C0(s->xC)->v5(s->x14, s->x20, s->x34, 3);
        }
        func_0027F570()->v3(s->x24, s->x34, 3);
        if (s->x2C) func_0027F570()->v4(s->x28, s->x34, 3);
        else func_0027F570()->v7(s->x28, s->x34, 3);
        for (int i = 0; i < 3; i++) s->x40[i] = s->x34[i];
        s->x30 = s->x2C;
        s->x4 = 1;
        s->x8 = 0;
    }
}
