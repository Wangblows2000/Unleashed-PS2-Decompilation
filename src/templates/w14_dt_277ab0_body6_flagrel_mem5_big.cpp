// Family template (offsets fixed): MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_@A1@ (out of line,
// flags 0; two polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)). User body:
// func_@A2@(this, word at +0x644); virtual slot 1 on the object at +0x370; func_@A3@(&m6d0); func_000DA190(&m830);
// func_000DA190(+0x4B0); release the intrusive object at +0x648 (inline Release: if counted, decrement, delete at
// zero; pointer not cleared); shared-flag release (u8 flag at +0x590; global count D_@A4@; func_000FAF80(&D_@A5@)
// at zero; global u8 D_@A6@ cleared; flag cleared). Members: C_@A7@ (vptr +0, inline empty destructor) : CD_@A8@
// (out of line, flags 0) at +0x5E8; CD_@A9@ at +0x6D0; boost::shared_ptr-like pair at +0x6E0; CD_000DAD50 at
// +0x6F0; CD_000DA130 at +0x830 (out of line, flags -1). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A2@(void* self, s32 v);
extern "C" void func_@A3@(void* p);
extern "C" void func_000DA190(void* p);
extern s32 D_@A4@;
extern u8 D_@A5@[];
extern u8 D_@A6@;
extern "C" void func_000FAF80(void* p);
#ifndef DEF_W14_SP_COUNTED_BASE
#define DEF_W14_SP_COUNTED_BASE
struct W14SpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~W14SpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) {
            destroy();
        }
    }
};
struct W14SharedCount {
    W14SpCountedBase* pi_;
    ~W14SharedCount() {
        if (pi_ != 0) {
            pi_->release();
        }
    }
};
#endif
struct W14Sp_@SELF@ {
    void* px;
    W14SharedCount pn;
};
struct W14RefObj2_@SELF@ {
    virtual ~W14RefObj2_@SELF@();
    u16 counted;
    s16 ref;
    void Release() {
        if (counted) {
            if (--ref == 0) {
                delete this;
            }
        }
    }
};
struct UnkM_@SELF@ {
    virtual void unk_v0();
    virtual void unk_v1();
};
#ifndef DEF_CD_@A8@
#define DEF_CD_@A8@
struct CD_@A8@ {
    virtual ~CD_@A8@();
};
#endif
#ifndef DEF_C_@A7@
#define DEF_C_@A7@
struct C_@A7@ : CD_@A8@ {
    virtual ~C_@A7@() {}
};
#endif
struct CD_@A9@ { u8 d[0x10]; ~CD_@A9@(); };
struct CD_000DAD50 { u8 d[0x140]; ~CD_000DAD50(); };
struct CD_000DA130 { u8 d[0x18]; ~CD_000DA130(); };
struct UnkP_@SELF@ {
    u8 unk0[0x1C];
    virtual ~UnkP_@SELF@();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6();
    virtual void unk_v7();
    virtual void unk_v8();
    virtual void unk_v9();
    u8 unk1[0x28];
};
struct UnkQ_@SELF@ {
    virtual ~UnkQ_@SELF@();
};
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ : UnkP_@SELF@, UnkQ_@SELF@ {
    virtual ~CD_@A1@();
};
#endif

struct C_@A0@ : CD_@A1@ {
    u8 pad0[0x370 - 0x4C];
    UnkM_@SELF@ m370;
    u8 pad1[0x590 - 0x374];
    u8 flag;
    u8 pad2[0x5E8 - 0x591];
    C_@A7@ mi;
    u8 pad3[0x644 - 0x5EC];
    s32 w644;
    W14RefObj2_@SELF@* r648;
    u8 pad4[0x6D0 - 0x64C];
    CD_@A9@ m6d0;
    W14Sp_@SELF@ sp;
    u8 pad5[0x6F0 - 0x6E8];
    CD_000DAD50 m6f0;
    CD_000DA130 m830;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    func_@A2@(this, w644);
    m370.unk_v1();
    func_@A3@(&m6d0);
    func_000DA190(&m830);
    func_000DA190((u8*)this + 0x4B0);
    if (r648) {
        r648->Release();
    }
    if (flag) {
        if (D_@A4@ > 0) {
            if (--D_@A4@ == 0) {
                func_000FAF80(D_@A5@);
                D_@A6@ = 0;
            }
            flag = 0;
        }
    }
}
