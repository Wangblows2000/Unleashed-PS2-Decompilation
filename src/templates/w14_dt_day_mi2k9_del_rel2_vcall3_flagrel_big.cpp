// Family template (ENM_DAY layout, offsets fixed): MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_@A1@ (out
// of line, flags 0; two polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)). User
// body: delete and clear the object at +0xA70; release the objects at +0xA74 and +0xA78 (inline Release, not
// cleared); virtual slot 1 on the objects at +0x5A0, +0x6F0, +0x840; shared-flag release (u8 flag at +0x990; global
// count D_@A3@; func_@A6@(&D_@A4@) at zero; global u8 D_@A5@ cleared; flag cleared). Members: C_@A7@ (vptr +0,
// inline empty destructor) : CD_@A8@ (out of line, flags 0) at +0xA0C; boost::shared_ptr-like pairs at +0xA7C and
// +0xB14; five C_@A9@ objects (16 bytes, vptr +0xC, inline empty destructor) at +0xAB0..+0xAF0; CD_000D2850 at
// +0xB1C (out of line, flags -1). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern s32 D_@A3@;
extern u8 D_@A4@[];
extern u8 D_@A5@;
extern "C" void func_@A6@(void* p);
#ifndef DEF_W14_REFOBJ
#define DEF_W14_REFOBJ
struct W14RefObj {
    virtual ~W14RefObj();
    u16 counted;
    s16 ref;
};
#endif
#ifndef DEF_W14_REFREL
#define DEF_W14_REFREL
static inline void W14RefRelease(W14RefObj*& p) {
    W14RefObj* q = p;
    if (q) {
        if (q->counted) {
            if (--q->ref == 0) {
                delete q;
            }
        }
        p = 0;
    }
}
#endif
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
struct UnkD_@SELF@ {
    virtual ~UnkD_@SELF@();
};
struct UnkM_@SELF@ {
    virtual void unk_v0();
    virtual void unk_v1();
};
struct UnkE_@SELF@ {
    s32 id;
    s32 unk4;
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
#ifndef DEF_C_@A9@
#define DEF_C_@A9@
struct C_@A9@ {
    u8 unk0[0xC];
    virtual ~C_@A9@() {}
};
#endif
struct CD_000D2850 { u32 d; ~CD_000D2850(); };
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
    u8 pad0[0x5A0 - 0x4C];
    UnkM_@SELF@ m5a0;
    u8 pad1[0x6F0 - 0x5A4];
    UnkM_@SELF@ m6f0;
    u8 pad2[0x840 - 0x6F4];
    UnkM_@SELF@ m840;
    u8 pad3[0x990 - 0x844];
    u8 flag;
    u8 pad4[0xA0C - 0x991];
    C_@A7@ mi;
    u8 pad5[0xA70 - 0xA10];
    UnkD_@SELF@* d70;
    W14RefObj2_@SELF@* r74;
    W14RefObj2_@SELF@* r78;
    W14Sp_@SELF@ sp1;
    u8 pad6[0xAB0 - 0xA84];
    C_@A9@ v0;
    C_@A9@ v1;
    C_@A9@ v2;
    C_@A9@ v3;
    C_@A9@ v4;
    u8 pad7[0xB14 - 0xB00];
    W14Sp_@SELF@ sp2;
    CD_000D2850 mb1c;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    if (d70) {
        delete d70;
        d70 = 0;
    }
    if (r74) {
        r74->Release();
    }
    if (r78) {
        r78->Release();
    }
    m5a0.unk_v1();
    m6f0.unk_v1();
    m840.unk_v1();
    if (flag) {
        if (D_@A3@ > 0) {
            if (--D_@A3@ == 0) {
                func_@A6@(D_@A4@);
                D_@A5@ = 0;
            }
            flag = 0;
        }
    }
}
