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
struct CVector_PHOENIX {
    f32 x; f32 y; f32 z;
    CVector_PHOENIX(const CVector_PHOENIX& o) { func_001F9760(this, &o); }
    virtual ~CVector_PHOENIX() {}
};
struct Idx { s32 v; Idx(s32 x) : v(x) {} };
struct FILEX { u8 p[0xC]; void* err; };
extern FILEX* D_0077F760[];
extern "C" char D_0099E6A0[];
extern "C" void func_0067D008(void*, const char*);
extern "C" void func_0067B560(void);
struct CC_00985B90;
extern "C" void func_00985B60(CC_00985B90*);
extern "C" void func_00984FF0(CC_00985B90*, u32, s32);
struct CC_00985B90 {
    u64 w[2];
    CC_00985B90();
    void set(u32 n) {
        if (n >= 0x80) {
            func_0067D008(D_0077F760[0]->err, D_0099E6A0);
            func_0067B560();
        }
        func_00984FF0(this, n, 1);
    }
} __attribute__((aligned(16)));
static inline CC_00985B90 make2(long k, long l) {
    u32 a[2];
    a[0] = k;
    a[1] = l;
    CC_00985B90 t;
    func_00985B60(&t);
    for (u32 i = 0; i < 2; i++) t.set(a[i]);
    return t;
}
static inline CC_00985B90 make1(long k) {
    u32 a[1];
    a[0] = k;
    CC_00985B90 t;
    func_00985B60(&t);
    for (u32 i = 0; i < 1; i++) t.set(a[i]);
    return t;
}
struct W1 {
    CC_00985B90 b;
    W1(Idx k) { b = make1(k.v); }
};
struct W {
    CC_00985B90 b;
    W(Idx k, Idx l) { b = make2(k.v, l.v); }
};
struct It {
    void* p;
    It(void* q) : p(q) {}
    It(const It& o) : p(o.p) {}
};
struct L;
extern "C" void func_00995170(L* l);
extern "C" It func_009950D0(L* l, It a, It b);
struct L {
    s32 a;
    s32 h4;
    void* w8;
    L() { func_00995170(this); }
    void clear() { func_009950D0(this, It(w8), It(&h4)); }
    ~L() { clear(); }
};
struct M { u8 b[0x40]; };
struct O {
    u8 p0[0x20]; u8 u20[4]; u8 p24[0x4D0 - 0x24]; M m4D0;
    u8 p1[0x5BC - 0x510]; void* p5BC;
    u8 p2[0x5D0 - 0x5C0]; CVector_PHOENIX v5D0; u8 p3[0x10]; f32 f5F0; f32 f5F4; void* p5F8;
};
extern "C" void func_001FD0F0(void*, L*, s32);
extern "C" void func_0059AC00(void*, f32);
extern "C" CVector_PHOENIX func_001F9D00(const M&);
extern "C" CVector_PHOENIX func_00984190(CVector_PHOENIX&, const CVector_PHOENIX&);
extern "C" void* func_002A5FC0(const CC_00985B90&);
extern "C" u32 func_002A64D0(void*);
extern "C" u32 func_002A61B0(void*, const CC_00985B90&);
extern "C" SPD func_009850D0(const u32&, const CVector_PHOENIX&, const CVector_PHOENIX&);
extern "C" SPD Message_MsgIsGuarding_PHOENIX_MakeSharedPtr_PHOENIX(void);
extern "C" u8 InvokeTargetByIdWithFileLine(void*, const char*, s32, s32, SPB);
extern "C" s32 func_001ED750(void*, s32, s32);
extern Idx D_008731D0;
extern Idx D_008731D4;
extern Idx D_008731E8;
extern void* D_008731B8;
extern void* D_00872F48;
extern CVector_PHOENIX D_007C2DD0;
extern "C" char D_0099F9F0[];
static inline const CVector_PHOENIX& Ref(const CVector_PHOENIX& v) { return v; }
extern "C" void func_0099C5F0(O* s) {
    L r;
    u32 mask;
    if (s->p5F8) {
        s->f5F0 += s->f5F4;
        func_0059AC00(s->p5BC, s->f5F0);
        func_001FD0F0(s->p5F8, &r, 0);
        if (r.a) {
            CVector_PHOENIX p0(Ref(func_001F9D00(s->m4D0)));
            CVector_PHOENIX p1(s->v5D0);
            SPD a = Message_MsgIsGuarding_PHOENIX_MakeSharedPtr_PHOENIX();
            if (InvokeTargetByIdWithFileLine(s->u20, D_0099F9F0, 0x6D, func_001ED750(D_00872F48, 0, 0), a)) {
                func_00984190(p1, D_007C2DD0);
            }
            mask = func_002A64D0(func_002A5FC0(W1(D_008731D0).b));
            mask = func_002A61B0(D_008731B8, W(D_008731D0, D_008731D4).b);
            mask = func_002A61B0((void*)mask, W(Idx(8), D_008731E8).b);
            InvokeTargetByIdWithFileLine(s->u20, D_0099F9F0, 0x76, func_001ED750(D_00872F48, 0, 0), func_009850D0(mask, p0, p1));
        }
    }
}
