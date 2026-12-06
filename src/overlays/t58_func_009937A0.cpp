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
class CVector_PHOENIX {
public:
    f32 x, y, z;
    CVector_PHOENIX(const CVector_PHOENIX& o) { func_001F9760(this, &o); }
    CVector_PHOENIX(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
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
static inline CC_00985B90 make1(long k) {
    u32 a[1];
    a[0] = k;
    CC_00985B90 t;
    func_00985B60(&t);
    for (u32 i = 0; i < 1; i++) t.set(a[i]);
    return t;
}
static inline CC_00985B90 make2(long k, long l) {
    u32 a[2];
    a[0] = k;
    a[1] = l;
    CC_00985B90 t;
    func_00985B60(&t);
    for (u32 i = 0; i < 2; i++) t.set(a[i]);
    return t;
}
struct W1 {
    CC_00985B90 b;
    W1(Idx k) { b = make1(k.v); }
};
struct W2 {
    CC_00985B90 b;
    W2(Idx k, Idx l) { b = make2(k.v, l.v); }
};
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002C2510(void* obj);
extern "C" void func_002C2570(void* obj, s32 flags);
extern "C" void func_002C5000(void* p, s32 a, s32 id, s32 b);
struct SndMgr { u8 u0; u8 pad[3]; void* u4; };
extern SndMgr* D_00873264;
extern s8 D_008742D8;
extern u8 D_0099FEA0[];
extern u8 D_009A00D0[];
static inline SndMgr* Mgr3() {
    if (!D_00873264) {
        if (!D_008742D8) {
            func_002C2510(D_0099FEA0);
            __register_global_object(D_0099FEA0, (void*)func_002C2570, D_009A00D0);
            D_008742D8 = 1;
        }
        D_00873264 = (SndMgr*)D_0099FEA0;
    }
    return D_00873264;
}
static inline void StopSnd(s32 a, s32 id) {
    SndMgr* m = Mgr3();
    if (m && m->u0 && m->u4) func_002C5000(m->u4, a, id, -1);
}
struct G {
    s32 a; s32 b; u8 c;
    void Stop(s32 id);
};
inline void G::Stop(s32 id) {
    G* g = this;
    if (g && id >= 0) {
        if (g->c) StopSnd(id, g->a);
        else StopSnd(id, g->b);
    }
}
extern G D_0099EB7C[];
struct M { u8 b[0x40]; };
struct O {
    u8 p0[4]; u16 u4; u8 p1[0x20 - 6]; u8 u20[4];
    u8 p2[0x4D0 - 0x24]; M m4D0; u8 p3[0x520 - 0x510]; CVector_PHOENIX v520;
    u8 p4[0xA04 - 0x530]; s32 uA04; u8 p5[0xA88 - 0xA08]; s32 uA88;
    u8 p6[0xB10 - 0xA8C]; CVector_PHOENIX vB10; u8 p7[0xC18 - 0xB20]; s32 uC18;
    u8 p8[0xC50 - 0xC1C]; s32 uC50; u8 p9[0x10EC - 0xC54]; s32 u10EC;
};
struct Msg { s32 u0; u8 p[0xC]; u8 u10[4]; };
extern "C" char D_0099EF40[];
extern "C" char D_0099EF60[];
extern "C" char D_0099EF10[];
extern Idx D_008731D0;
extern Idx D_008731D4;
extern Idx D_008731DC;
extern Idx D_008731E8;
extern void* D_008731B8;
extern "C" s32 func_00995060(void*, const char*);
extern "C" CVector_PHOENIX func_001F9D00(const M&);
extern "C" void* func_002A5FC0(const CC_00985B90&);
extern "C" u32 func_002A64D0(void*);
extern "C" u32 func_002A61B0(void*, const CC_00985B90&);
extern "C" SPD func_009850D0(const u32&, const CVector_PHOENIX&, const CVector_PHOENIX&);
extern "C" void InvokeTargetByIdWithFileLine(void*, const char*, s32, s32, SPB);
extern "C" void func_00995570(O*, s32);
static inline const CVector_PHOENIX& Ref(const CVector_PHOENIX& v) { return v; }
extern "C" s32 func_009937A0(O* s, Msg* m) {
    u32 mask;
    if (s->u4 & 1) return 0;
    if (func_00995060(m->u10, D_0099EF40) == 0) {
        CVector_PHOENIX a(Ref(func_001F9D00(s->m4D0)));
        CVector_PHOENIX b(0.0f, 0.0f, 0.0f);
        mask = func_002A64D0(func_002A5FC0(W1(D_008731D0).b));
        mask = func_002A61B0(D_008731B8, W2(D_008731D0, D_008731D4).b);
        mask = func_002A61B0((void*)mask, W2(Idx(8), D_008731E8).b);
        InvokeTargetByIdWithFileLine(s->u20, D_0099EF10, 0xEE2, m->u0, func_009850D0(mask, a, b));
        return 1;
    }
    if (func_00995060(m->u10, D_0099EF60) == 0) {
    if ((u32)(s->uA88 - 2) < 3) return 0;
    if (s->uC18 == 0) return 0;
    if (s->uA04 != 7 && s->uA04 != 6) {
        D_0099EB7C->Stop(s->u10EC);
        s->uA88 = -1;
        s->uC50++;
        func_00995570(s, 0xB);
    }
    mask = func_002A61B0(D_008731B8, W1(D_008731DC).b);
    InvokeTargetByIdWithFileLine(s->u20, D_0099EF10, 0xEF1, m->u0, func_009850D0(mask, s->v520, s->vB10));
    return 1;
    }
    return 0;
}
