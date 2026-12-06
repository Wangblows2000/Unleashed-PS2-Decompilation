#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
struct M8E5900 {
    f32 m[16];
    M8E5900() {}
    M8E5900(const M8E5900& o) { func_001FA490(this, &o); }
};
struct Q8E5900 { f32 x, y, z, w; Q8E5900() {} };
class UnkVirt_008E5900 {
public:
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u8 pad6[0x1C - 6];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual const M8E5900& v24();
    u8 pad20[0x530 - 0x20];
    u8 unk530[0x40];
};
struct S8E5900 {
    u8 pad0[0xA0];
    f32 timer;
    f32 angX;
    f32 angY;
};
extern "C" {
extern void* D_00873234;
extern s8 D_00873F90;
extern u8 D_00948170[];
extern u8 D_00948640[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002AF780(void* mgr, s32 a, M8E5900* m, s32 b, s32 c);
UnkVirt_008E5900* func_00164070(S8E5900* s);
M8E5900 func_001F8A30(void* src);
void func_001F9F50(M8E5900* m, s32 a);
void func_001F9FE0(M8E5900* m, s32 a);
Q8E5900 func_001F8B90(M8E5900* m);
void func_00278BB0(UnkVirt_008E5900* o, Q8E5900* q);
f32 func_001640A0(S8E5900* s);
f32 func_001EC4E0(f32 v);
void func_001FA090(M8E5900* m, f32 x, f32 y, f32 z);
void func_00278AB0(UnkVirt_008E5900* o);
}
extern "C" void EnmSpinnerBase_CStateBlow_vfunc05_ENM_DAY(S8E5900* self) {
    UnkVirt_008E5900* o = func_00164070(self);
    M8E5900 m = func_001F8A30(o->unk530);
    func_001F9F50(&m, (s32)(182.04445f * self->angX));
    func_001F9FE0(&m, (s32)(182.04445f * self->angY));
    Q8E5900 q = func_001F8B90(&m);
    func_00278BB0(o, &q);
    self->timer += func_001EC4E0(func_001640A0(self));
    if (self->timer >= 1.5f) {
        M8E5900 s = o->v24();
        func_001FA090(&s, 2.0f, 2.0f, 2.0f);
        if (!D_00873234) {
            if (!D_00873F90) {
                func_002AF3C0(D_00948170);
                func_00539F80(D_00948170, (void*)func_002AF400, D_00948640);
                D_00873F90 = 1;
            }
            D_00873234 = D_00948170;
        }
        func_002AF780(D_00873234, 0, &s, 0, 1);
        func_00278AB0(o);
        o->unk4 |= 1;
    }
}
