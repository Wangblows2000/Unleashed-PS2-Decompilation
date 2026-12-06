#include "common.h"
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void add_ref_copy() { ++use_count_; }
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr(void* p, const UnkSharedCount& c) : px(p), pn(c) {}
};
struct SPD { void* px; UnkSharedCount pn; };
struct SPB : UnkSharedPtr { SPB(const SPD& r) : UnkSharedPtr(r.px, r.pn) {} };
extern "C" void func_001F9760(void*, const void*);
struct CVector_KEEPER {
    f32 x; f32 y; f32 z;
    CVector_KEEPER(const CVector_KEEPER& o) { func_001F9760(this, &o); }
    virtual ~CVector_KEEPER() {}
};
struct Idx { s32 v; Idx(s32 x) : v(x) {} };
struct FILEX { u8 p[0xC]; void* err; };
extern FILEX* D_0077F760[];
extern "C" char D_0099EE20[];
extern "C" void func_0067D008(void*, const char*);
extern "C" void func_0067B560(void);
struct CC_00992DF0;
extern "C" void func_00992DC0(CC_00992DF0*);
extern "C" void func_00991CD0(CC_00992DF0*, u32, s32);
struct CC_00992DF0 {
    u64 w[2];
    CC_00992DF0();
    void set(u32 n) {
        if (n >= 0x80) {
            func_0067D008(D_0077F760[0]->err, D_0099EE20);
            func_0067B560();
        }
        func_00991CD0(this, n, 1);
    }
} __attribute__((aligned(16)));
static inline CC_00992DF0 make2(long k, long l) {
    u32 a[2];
    a[0] = k;
    a[1] = l;
    CC_00992DF0 t;
    func_00992DC0(&t);
    for (u32 i = 0; i < 2; i++) t.set(a[i]);
    return t;
}
struct W {
    CC_00992DF0 b;
    W(Idx k, Idx l) { b = make2(k.v, l.v); }
};
struct It {
    void* p;
    It(void* q) : p(q) {}
    It(const It& o) : p(o.p) {}
};
struct CC_0099C300;
extern "C" It func_0099C260(CC_0099C300*, It, It);
struct CC_0099C300 {
    s32 n0;
    s32 h4;
    void* w8;
    CC_0099C300();
    ~CC_0099C300() { func_0099C260(this, It(w8), It(&h4)); }
};
struct M { u8 b[0x40]; };
struct Z { u8 p[0x381]; u8 b381; };
struct O {
    u8 p0[0x4D0]; M m4D0;
    u8 p1[0x5BC - 0x510]; void* u5BC; f32 f5C0;
    u8 p2[0x5F0 - 0x5C4]; s32 u5F0;
    u8 p3[0x608 - 0x5F4]; f32 f608;
    u8 p4[0x630 - 0x60C]; CVector_KEEPER v630; s32 p640; void* u644; f32 f648; f32 f64C;
    u8 p5[0x654 - 0x650]; s32 u654;
};
extern "C" void func_0059AC00(void*, f32);
extern "C" void func_001FD0F0(void*, CC_0099C300*, s32);
extern "C" CVector_KEEPER func_001F9D00(const M&);
extern "C" CVector_KEEPER func_00984890(void*, const CVector_KEEPER&);
extern "C" u32 func_002A61B0(void*, const CC_00992DF0&);
extern "C" SPD Message_MsgDamage_KEEPER_MakeSharedPtr_KEEPER(const u32&, const CVector_KEEPER&, const CVector_KEEPER&);
extern "C" void InvokeTargetByIdWithFileLine(void*, const char*, s32, s32, SPB);
extern "C" s32 func_001ED750(void*, s32, s32);
extern Idx D_008731F0;
extern Idx D_00873200;
extern void* D_008731B8;
extern void* D_00872F48;
extern Z* D_008730C4;
extern "C" char D_0099F230[];
static inline const CVector_KEEPER& Ref(const CVector_KEEPER& v) { return v; }
extern "C" void func_0099CB70(O* s) {
    u32 mask;
    CC_0099C300 r;
    if (s->u644) {
        if (s->f608 == 0.0f || s->f5C0 <= s->f608) {
            s->f648 += s->f64C;
            func_0059AC00(s->u5BC, s->f648);
        }
        func_001FD0F0(s->u644, &r, 0);
        if (r.n0) {
            CVector_KEEPER p0(Ref(func_001F9D00(s->m4D0)));
            CVector_KEEPER p1(s->v630);
            if (s->u5F0) {
                mask = func_002A61B0(D_008731B8, W(Idx(8), D_00873200).b);
            } else {
                func_00984890(&p1, s->v630);
                mask = func_002A61B0(D_008731B8, W(Idx(8), D_008731F0).b);
            }
            InvokeTargetByIdWithFileLine((u8*)s + 0x20, D_0099F230, 0x98, func_001ED750(D_00872F48, 0, 0), Message_MsgDamage_KEEPER_MakeSharedPtr_KEEPER(mask, p0, p1));
            if (s->u5F0 == 0 && s->u654 == 0) {
                D_008730C4->b381 = 1;
                s->u654 = 1;
            }
        }
    }
}
