// Family template (offsets fixed): MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_001089E0 (out of line,
// flags 0; two polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)). User body:
// release the handle at +0x210 with func_002AFBD0 through the shared static manager (function-local static D_@A7@
// behind an inlined accessor: pointer cache D_00873234, guard D_@A6@, node D_@A8@); func_@A1@(this);
// func_@A2@(this); func_@A3@(this); shared-flag release (u8 flag at +0x170; global count D_@A4@; func_@A9@(&D_@A5@)
// at zero; global u8 D_00874364 cleared; flag cleared). Members: CD_000DBD90 at +0x174, CD_000DA130 at +0x190 (out of line,
// flags -1); objects of class C_0086CAC8 (16 bytes, vptr +0xC, inline empty destructor) at +0x1C0, +0x1D0, +0x1F0;
// a holder at +0x220 with a C_0086CAC8 at +0x20; boost::shared_ptr-like pair at +0x25C. Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A1@(void* self);
extern "C" void func_@A2@(void* self);
extern "C" void func_@A3@(void* self);
extern s32 D_@A4@;
extern u8 D_@A5@[];
extern u8 D_00874364;
extern "C" void func_@A9@(void* p);
#ifndef DEF_W14_HANDLE_MANAGER
#define DEF_W14_HANDLE_MANAGER
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" void func_002AFBD0(void* mgr, s32 handle);
#endif
extern void* D_00873234;
extern s8 D_@A6@;
extern u8 D_@A7@[];
extern u8 D_@A8@[];
static inline void* W14Mgr_@SELF@() {
    if (!D_00873234) {
        if (!D_@A6@) {
            func_002AF3C0(D_@A7@);
            __register_global_object(D_@A7@, (void*)func_002AF400, D_@A8@);
            D_@A6@ = 1;
        }
        D_00873234 = D_@A7@;
    }
    return D_00873234;
}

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
#ifndef DEF_C_0086CAC8
#define DEF_C_0086CAC8
struct C_0086CAC8 {
    u8 unk0[0xC];
    virtual ~C_0086CAC8() {}
};
#endif
struct UnkH_@SELF@ {
    u8 unk0[0x20];
    C_0086CAC8 v;
    ~UnkH_@SELF@() {}
};
struct CD_000DBD90 { u8 d[0x1C]; ~CD_000DBD90(); };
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
#ifndef DEF_CD_001089E0
#define DEF_CD_001089E0
struct CD_001089E0 : UnkP_@SELF@, UnkQ_@SELF@ {
    virtual ~CD_001089E0();
};
#endif

struct C_@A0@ : CD_001089E0 {
    u8 pad0[0x170 - 0x4C];
    u8 flag;
    u8 pad1[3];
    CD_000DBD90 m174;
    CD_000DA130 m190;
    u8 pad2[0x1C0 - 0x1A8];
    C_0086CAC8 v1c0;
    C_0086CAC8 v1d0;
    u8 pad3[0x1F0 - 0x1E0];
    C_0086CAC8 v1f0;
    s32 handle;
    u8 pad4[0x220 - 0x204];
    UnkH_@SELF@ h;
    u8 pad5[0x25C - 0x250];
    W14Sp_@SELF@ sp;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    func_002AFBD0(W14Mgr_@SELF@(), *(s32*)((u8*)this + 0x210));
    func_@A1@(this);
    func_@A2@(this);
    func_@A3@(this);
    if (flag) {
        if (D_@A4@ > 0) {
            if (--D_@A4@ == 0) {
                func_@A9@(D_@A5@);
                D_00874364 = 0;
            }
            flag = 0;
        }
    }
}
