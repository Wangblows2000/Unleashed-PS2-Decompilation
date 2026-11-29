#include "common.h"
class UnkVirt_002C3570 { public: char pad[8];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11(s8 a); virtual void v12(); virtual s32 v13(s8 a, s32 b); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(s8 a, s32 b, s32 c); };
struct S2C3570 {
    char pad0[0x20]; s8 b20; s8 b21; char pad22[2]; s32 w24; s32 w28; s32 w2C; s32 w30; s32 w34; char pad38[0xC];
    s32 w44; s32 w48; char pad4C[8]; s32 w54; s32 w58; s32 w5C; s32 w60; char pad64[4]; s32 a68[8]; char pad88[0x14C - 0x88]; s32 w14C;
};
extern "C" void func_002C3A80(S2C3570*, s32);
extern "C" UnkVirt_002C3570* func_002C3480(S2C3570*);
extern "C" s32 func_002C3340(s32);
extern "C" void func_002C3A50(S2C3570*);
extern "C" void func_002C3A70(S2C3570*);
extern "C" void func_002C3A60(S2C3570*);
extern "C" void func_002C1F50(S2C3570*, s32);
extern "C" void func_002C3570(S2C3570* s) {
    func_002C3A80(s, 1);
    s->w28 = 0;
    s->w60 = 0;
    s->w2C = 0;
    s->w14C = 0;
    s->b21 = 0;
    for (int i = 0; i < 8; i++) s->a68[i] = 0;
    s->w24 = 0;
    UnkVirt_002C3570* o = func_002C3480(s);
    if (o) {
        o->v11(s->b20);
        s32 r = o->v13(s->b20, 2);
        o->v22(s->b20, r, 2);
        s32 v = func_002C3340(o->v13(s->b20, 2));
        s->w30 = v; s->w34 = v; s->w44 = v; s->w48 = v;
        s->w54 = 0; s->w58 = 0; s->w5C = 0;
    }
    func_002C3A50(s);
    func_002C3A70(s);
    func_002C3A60(s);
    func_002C1F50(s, 0);
}
