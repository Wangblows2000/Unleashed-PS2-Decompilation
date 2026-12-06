#include "common.h"
extern "C" void func_001F9760(void*, const void*);
struct CVector_MORAY {
    f32 x, y, z;
    CVector_MORAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_MORAY(const CVector_MORAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_MORAY() {}
};
typedef CVector_MORAY V;
struct Cnt { s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy(); };
struct SC {
    Cnt* pi;
    SC(const SC& o) : pi(o.pi) { if (pi != 0) pi->use++; }
    ~SC() { Cnt* q = pi; if (q) { if (--q->use == 0) { q->dispose(); if (--q->weak == 0) q->destroy(); } } }
};
struct SP2 { void* px; SC pn; };
struct SP { void* px; SC pn; SP(const SP2& o) : px(o.px), pn(o.pn) {} };
struct Idx { s32 v; };
struct G { u8 p0[0xC]; void* uC; };
extern "C" G* D_0077F760[];
extern "C" char D_009A4530[];
extern "C" void func_0067D008(void*, const char*);
extern "C" void func_0067B560();
struct CC_009957F0;
extern "C" void func_009957C0(CC_009957F0*);
extern "C" void func_00995550(CC_009957F0*, long, s32);
struct CC_009957F0 {
    u64 w[2];
    CC_009957F0();
    void set(const Idx& n) {
        if ((unsigned long)n.v >= 0x80) {
            func_0067D008(D_0077F760[0]->uC, D_009A4530);
            func_0067B560();
        }
        func_00995550(this, n.v, 1);
    }
} __attribute__((aligned(16)));
static inline CC_009957F0 make(Idx k) {
    Idx a[1];
    a[0] = k;
    CC_009957F0 t;
    func_009957C0(&t);
    for (u32 i = 0; i < 1; i++) t.set(a[i]);
    return t;
}
extern "C" u32 func_002A5FC0(const CC_009957F0&);
static inline u32 getMask(Idx k) {
    CC_009957F0 m;
    m = make(k);
    return func_002A5FC0(m);
}
struct M { u8 b[64]; };
struct Q { f32 x, y, z, w; };
struct T { u8 b[16]; T() {} };
static inline T* P(const T& t) { return (T*)&t; }
struct Hit { u8 b; u8 p1[0xF]; V n; V p; u8 p40[0x10]; Hit() : b(0), n(0.0f, 1.0f, 0.0f), p(0.0f, 0.0f, 0.0f) {} };
class Xv { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void*); };
class S {
public:
    u8 p0[0x1C];
    virtual void v0(); virtual f32 v1();
    u8 p20[0xC0 - 0x20]; M uC0; u8 p100[0x1D0 - 0x100]; V u1D0; u32 u1E0; u8 p1E4[0x1F0 - 0x1E4]; V u1F0;
};
extern "C" Idx D_008731DC;
extern "C" u8 D_009A4680[];
extern "C" V D_007C2DD0;
extern "C" V func_001F7E60();
extern "C" V func_00987970(const V*, f32);
extern "C" V func_00987960(const V*, const V*);
extern "C" V func_00984220(V*, const V*);
extern "C" V func_001F9D00(const void*);
extern "C" void func_001F8B90(Q*, const void*);
extern "C" void func_001F92E0(V*, const V*);
extern "C" Xv* func_00109970(S*, s32);
extern "C" void func_00211690(Xv*, const Q*);
extern "C" void func_00212DD0(Xv*, const V*);
extern "C" void func_002119A0(Xv*, const V*);
extern "C" void func_0020F470(Xv*, f32);
extern "C" Q func_00211970(Xv*);
extern "C" V func_00212E20(Xv*);
extern "C" void func_00361250(Xv*, const V*);
extern "C" void func_00211A00(Xv*, Hit*, f32, V*, s32);
extern "C" void func_001F9A70(V*, const V*, const V*);
extern "C" void func_001F94D0(V*, f32);
extern "C" f32 func_001F93A0(const V*);
extern "C" T* func_001FE860(T*, s32, s32, s32);
extern "C" T* func_001FEA90(T*, s32, s32, s32);
extern "C" void* func_001FEE70(T*, T*);
extern "C" M func_001FA1B0(const Q*);
extern "C" void func_001F9D70(M*, const V*);
extern "C" SP2 Message_MsgDamage_MORAY_MakeSharedPtr_3_MORAY(const u32&, const V&, const V&);
extern "C" s32 func_0010BB70(void*);
extern "C" void func_0010BD30(void*, void*, s32, s32, SP, f32);
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" s32 func_002AF780(void*, s32, void*, s32, s32);
extern "C" void* D_00873234;
extern "C" s8 D_00874350;
extern "C" u8 D_009A6450[];
extern "C" u8 D_009A67B8[];
static inline void* inst() {
    if (D_00873234 == 0) {
        if (D_00874350 == 0) {
            func_002AF3C0(D_009A6450);
            func_00539F80(D_009A6450, (void*)func_002AF400, D_009A67B8);
            D_00874350 = 1;
        }
        D_00873234 = D_009A6450;
    }
    return D_00873234;
}
extern "C" void func_00996D10(S* s) {
    if (s->u1E0 == 2) return;
    f32 dt = s->v1();
    V vel = func_00987970(&func_001F7E60(), dt);
    V pos = func_001F9D00(&s->uC0);
    Q q;
    func_001F8B90(&q, &s->uC0);
    V w(s->u1D0);
    Hit h;
    func_001F92E0(&w, &func_00987960(&vel, &s->u1F0));
    func_00211690(func_00109970(s, 0), &q);
    func_00212DD0(func_00109970(s, 0), &pos);
    func_002119A0(func_00109970(s, 0), &w);
    Xv* x = func_00109970(s, 0);
    func_0020F470(x, s->v1());
    q = func_00211970(func_00109970(s, 0));
    func_00984220(&pos, &func_00212E20(func_00109970(s, 0)));
    func_00361250(func_00109970(s, 0), &s->u1F0);
    func_00211A00(func_00109970(s, 0), &h, dt, &w, 1);
    if (h.b) {
        func_001F9A70(&w, &w, &h.n);
        func_001F94D0(&w, 0.25f);
        if (func_001F93A0(&w) <= func_001F93A0(&vel)) {
            func_00984220(&w, &D_007C2DD0);
        } else {
            Xv* y = func_00109970(s, 0);
            T* a = func_001FE860(P(T()), 0x1B, 0x23, 0x12);
            y->v3(func_001FEE70(a, func_001FEA90(P(T()), 0x1B, 0xB, 0x23)));
            func_002AF780(inst(), 0x17, &s->uC0, 0, 1);
        }
        func_001F92E0(&pos, &func_00987970(&w, dt));
    }
    func_00984220(&s->u1D0, &w);
    func_001FA1B0(&q);
    func_001F9D70(&s->uC0, &pos);
    if (h.b) {
        if (s->u1E0 == 3) {
            s->u1E0 = 1;
            u32 mask = getMask(D_008731DC);
            func_0010BD30(s->p20, D_009A4680, 0x133, func_0010BB70(s->p20), Message_MsgDamage_MORAY_MakeSharedPtr_3_MORAY(mask, D_007C2DD0, D_007C2DD0), 0.0f);
        }
        if (s->u1E0 != 1) s->u1E0 = 1;
    }
}
