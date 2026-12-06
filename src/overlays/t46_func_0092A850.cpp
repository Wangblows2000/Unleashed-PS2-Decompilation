#include "common.h"
class C_008621F8 {
public:
    f32 x, y, z;
    C_008621F8(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_008621F8(const C_008621F8& o);
    virtual ~C_008621F8() {}
};
extern "C" void func_001F9760(C_008621F8* d, const C_008621F8* s);
inline C_008621F8::C_008621F8(const C_008621F8& o) { func_001F9760(this, &o); }
struct Cnt {
    long use_count_;
    long weak_count_;
    virtual ~Cnt();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            if (--weak_count_ == 0) destroy();
        }
    }
};
struct SC {
    Cnt* pi_;
    SC(const SC& r) : pi_(r.pi_) { if (pi_ != 0) add(); }
    void add() { ++pi_->use_count_; }
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SP {
    void* px;
    SC pn;
};
struct G { u8 p0[0xC]; void* uC; };
struct Idx { s32 v; };
extern "C" G* D_0077F760[];
extern "C" u8 D_0093CC60[];
extern "C" u8 D_00945370[];
extern "C" Idx D_008731DC;
extern "C" void* D_008731BC;
extern "C" void func_0067D008(void* f, const void* s);
extern "C" void func_0067B560();
struct CC_008D38C0;
extern "C" void func_008D3890(CC_008D38C0* b);
extern "C" void func_008D24C0(CC_008D38C0* b, s32 n, s32 v);
struct CC_008D38C0 {
    u64 w[2];
    CC_008D38C0();
    void set(s32 n) {
        if ((unsigned long)n >= 0x80) {
            func_0067D008(D_0077F760[0]->uC, D_0093CC60);
            func_0067B560();
        }
        func_008D24C0(this, n, 1);
    }
} __attribute__((aligned(16)));
static inline CC_008D38C0 make(Idx k) {
    s32 a[1];
    a[0] = k.v;
    CC_008D38C0 t;
    func_008D3890(&t);
    for (u32 i = 0; i < 1; i++) t.set(a[i]);
    return t;
}
struct S { u8 p0[0x20]; u8 u20[0x598 - 0x20]; s32 u598; s32 u59C; u8 p5A0[8]; s32 u5A8; };
struct X40 { u8 b[0x40]; };
extern "C" void func_002F7D40(s32 a, X40* b, S* c);
extern "C" s32 func_008D33A0(void* a, s32 b);
extern "C" C_008621F8 D_007C2DD0;
struct X { s32 v; u8 p4[0xC]; u8 u10[4]; };
class DV : public C_008621F8 { public: DV(); };
extern "C" C_008621F8 func_001F9D00(void* p);
extern "C" u32 func_002A61B0(void* a, const CC_008D38C0& b);
extern "C" SP Message_MsgDamage_ENM_DAY_MakeSharedPtr_2_ENM_DAY(const u32& m, const C_008621F8& a, const C_008621F8& b);
inline u32 getmask(Idx k) {
    CC_008D38C0 m;
    m = make(k);
    return func_002A61B0(D_008731BC, m);
}
extern "C" void InvokeTargetByIdWithFileLine(void* a, void* b, s32 c, s32 d, SP e);
extern "C" s32 func_0092A850(S* s, X* a) {
    if (s->u5A8 == 0) return 0;
    s32 r = 0;
    if (func_008D33A0(a->u10, s->u59C) == 0) r = 1;
    if (r == 1) {
        X40 x;
        func_002F7D40(s->u598, &x, s);
        u32 mask = getmask(D_008731DC);
        C_008621F8 v = func_001F9D00(&x);
        SP q = Message_MsgDamage_ENM_DAY_MakeSharedPtr_2_ENM_DAY(mask, v, D_007C2DD0);
        InvokeTargetByIdWithFileLine(s->u20, D_00945370, 0xF6, a->v, q);
    }
    return 1;
}
