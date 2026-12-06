#include "common.h"
extern "C" {
void func_000E6290(void* p);
void func_000E6280(void* p);
void func_000E6270(void* p);
void CVector_Construct36(void* p);
void func_000E6260(void* p);
void func_000E6220(void* p);
void func_000E61D0(void* p);
void func_000E6190(void* p);
void func_000E6150(void* p);
void func_000E6110(void* p);
void func_000E6100(void* p);
void func_000E60E0(void* p);
void func_000E60D0(void* p);
void func_000E6090(void* p);
void func_000E6060(void* p);
void func_000E6010(void* p);
void func_000E5FD0(void* p);
void func_000E5FA0(void* p);
}
extern "C" u8 D_0084A2C0[];
struct M {
    s32 w[16];
    M() {
        func_000E6290(this);
        func_000E6280(this);
        func_000E6270(this);
        CVector_Construct36(this);
        func_000E6260(this);
        func_000E6220(this);
        func_000E61D0(this);
        func_000E6190(this);
        func_000E6150(this);
        func_000E6110(this);
        func_000E6100(this);
        func_000E60E0(this);
        func_000E60D0(this);
        func_000E6090(this);
        func_000E6060(this);
        func_000E6010(this);
        func_000E5FD0(this);
        func_000E5FA0(this);
    }
    ~M() { *(void**)&w[7] = D_0084A2C0; }
};
struct W {
    s32 a;
    s32 b;
    char pad[8];
    M m;
    W() { b = -1; }
    W& operator=(const W& o) { a = o.a; b = o.b; m = o.m; return *this; }
};
struct Tbl { s32 count; s32 pad; W* ptr; };
struct UnkCounted_00297310 { long use_count_; long weak_count_; virtual ~UnkCounted_00297310(); virtual void dispose(); virtual void destroy();
    void release() { if (--use_count_ == 0) { dispose(); if (--weak_count_ == 0) destroy(); } } };
struct SC { UnkCounted_00297310* pi_;
    SC(const SC& o) : pi_(o.pi_) { if (pi_ != 0) pi_->use_count_++; }
    ~SC() { if (pi_ != 0) pi_->release(); } };
struct SP { void* px; SC pn; };
struct SP2 { void* px; SC pn; SP2(const SP& o) : px(o.px), pn(o.pn) {} };
struct Owner { char p0[0x20]; char log[1]; };
struct Obj { char p0[0x20]; Owner* owner; void* x24; char p28[8]; s32 x30; s32 x34; s32 x38; s32 x3C;
    char p40[0x4B4 - 0x40]; Tbl tbl[39]; char p688[4]; u8 x68C; };
extern "C" u8 D_007CBEE0[];
extern "C" s32 func_00296D00(Obj*, s32, s32);
extern "C" s32 func_00296C50(Obj*, s32);
extern "C" SP Message_MsgChange3DMode_MakeSharedPtr();
extern "C" SP Message_MsgChange2DMode_MakeSharedPtr();
extern "C" SP Message_MsgChangeForwardMode_MakeSharedPtr();
extern "C" void InvokeTargetByIdWithFileLine(void*, u8*, int, void*, SP2);
extern "C" void func_000F6A30(Owner*, s32, W*, f32, void*);
extern "C" void func_00297310(Obj* o, s32 a1, s32 a2, s32 a3, void* c, f32 t) {
    if (o->x68C == 1) {
        s32 cur = func_00296D00(o, o->x34, o->x38);
        s32 nxt = func_00296D00(o, a1, a2);
        if (cur != 0 && nxt == 0) InvokeTargetByIdWithFileLine(o->owner->log, D_007CBEE0, 0x7A0, o->x24, Message_MsgChange3DMode_MakeSharedPtr());
        if (cur != 1 && nxt == 1) InvokeTargetByIdWithFileLine(o->owner->log, D_007CBEE0, 0x7A5, o->x24, Message_MsgChange2DMode_MakeSharedPtr());
        if (cur != 2 && nxt == 2) InvokeTargetByIdWithFileLine(o->owner->log, D_007CBEE0, 0x7AA, o->x24, Message_MsgChangeForwardMode_MakeSharedPtr());
    }
    o->x30 = 1;
    o->x34 = a1;
    o->x38 = a2;
    o->x3C = a3;
    s32 k = func_00296C50(o, o->x34);
    W w;
    if (o->tbl[k].ptr != 0 && o->x38 >= 0 && o->x38 < o->tbl[k].count) w = o->tbl[k].ptr[o->x38];
    w.a = o->x3C;
    func_000F6A30(o->owner, o->x34, &w, t, c);
}
