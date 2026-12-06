#include "common.h"
struct UnkCounted_00297800 { long use_count_; long weak_count_; virtual ~UnkCounted_00297800(); virtual void dispose(); virtual void destroy();
    void release() { if (--use_count_ == 0) { dispose(); if (--weak_count_ == 0) destroy(); } } };
struct SC { UnkCounted_00297800* pi_;
    SC(const SC& o) : pi_(o.pi_) { if (pi_ != 0) pi_->use_count_++; }
    ~SC() { if (pi_ != 0) pi_->release(); } };
struct SP { void* px; SC pn; };
struct SP2 { void* px; SC pn; SP2(const SP& o) : px(o.px), pn(o.pn) {} };
struct Blk { s32 w[16]; };
struct Arg { s32 x0; s32 x4; char p8[8]; Blk b; };
struct Owner { char p0[0x20]; char log[1]; };
struct Obj { char p0[0x20]; Owner* owner; void* x24; char p28[8]; s32 x30; s32 x34; s32 x38; s32 x3C; s32 x40; s32 x44; char p48[8]; Blk b;
    char p90[0x68C - 0x90]; u8 x68C; };
extern "C" u8 D_007CBEE0[];
extern "C" s32 func_00296D00(Obj*, s32, s32);
extern "C" SP Message_MsgChange3DMode_MakeSharedPtr();
extern "C" SP Message_MsgChange2DMode_MakeSharedPtr();
extern "C" SP Message_MsgChangeForwardMode_MakeSharedPtr();
extern "C" void InvokeTargetByIdWithFileLine(void*, u8*, int, void*, SP2);
extern "C" void func_000F6A30(Owner*, s32, Arg*, f32, void*);
extern "C" void func_00297800(Obj* o, Arg* a, void* c, f32 t) {
    if (o->x68C == 1) {
        s32 cur = func_00296D00(o, o->x34, o->x38);
        s32 nxt = func_00296D00(o, a->x4, -1);
        if (cur != 0 && nxt == 0) InvokeTargetByIdWithFileLine(o->owner->log, D_007CBEE0, 0x7DB, o->x24, Message_MsgChange3DMode_MakeSharedPtr());
        if (cur != 1 && nxt == 1) InvokeTargetByIdWithFileLine(o->owner->log, D_007CBEE0, 0x7E0, o->x24, Message_MsgChange2DMode_MakeSharedPtr());
        if (cur != 2 && nxt == 2) InvokeTargetByIdWithFileLine(o->owner->log, D_007CBEE0, 0x7E5, o->x24, Message_MsgChangeForwardMode_MakeSharedPtr());
    }
    o->x30 = 2;
    o->x34 = a->x4;
    o->x38 = -1;
    o->x3C = a->x0;
    o->x40 = a->x0;
    o->x44 = a->x4;
    o->b = a->b;
    func_000F6A30(o->owner, a->x4, a, t, c);
}
