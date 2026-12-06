#include "common.h"
struct CVector_ENM_DAY {
    f32 x, y, z;
    CVector_ENM_DAY() {}
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_ENM_DAY() {}
};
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
extern "C" u8 D_009449D0[];
extern "C" Idx D_008731DC;
extern "C" void* D_008731BC;
extern "C" void func_0067D008(void* f, const void* s);
extern "C" void func_0067B560();
struct CC_008D38C0;
extern "C" void func_008D3890(CC_008D38C0* b);
extern "C" void func_008D24C0(CC_008D38C0* b, Idx n, s32 v);
struct CC_008D38C0 {
    u64 w[2];
    CC_008D38C0();
    void set(const Idx& n) {
        if ((unsigned long)n.v >= 0x80) {
            func_0067D008(D_0077F760[0]->uC, D_0093CC60);
            func_0067B560();
        }
        func_008D24C0(this, n, 1);
    }
} __attribute__((aligned(16)));
static inline CC_008D38C0 make(Idx k) {
    Idx a[1];
    a[0] = k;
    CC_008D38C0 t;
    func_008D3890(&t);
    for (u32 i = 0; i < 1; i++) t.set(a[i]);
    return t;
}
struct S { u8 p0[4]; u16 u4; u8 p6[0x20 - 6]; u8 u20[0x4B0]; u8 u4D0[0xD38 - 0x4D0]; s32 uD38; u8 pD3C[0x1700 - 0xD3C]; s32 u1700; };
struct X { s32 v; };
extern "C" CVector_ENM_DAY func_001F9D00(void* p);
extern "C" u32 func_002A61B0(void* a, const CC_008D38C0& b);
extern "C" SP Message_MsgDamage_ENM_DAY_MakeSharedPtr_ENM_DAY(const u32& m, const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" void InvokeTargetByIdWithFileLine(void* a, void* b, s32 c, s32 d, SP e);
extern "C" s32 func_00926B90(S* s, X* a) {
    if ((s->u4 & 1) || s->u1700 == 1) return 0;
    CVector_ENM_DAY p = func_001F9D00(s->u4D0);
    CVector_ENM_DAY z(0.0f, 0.0f, 0.0f);
    u32 mask;
    Idx k = D_008731DC;
    CC_008D38C0 m;
    m = make(k);
    mask = func_002A61B0(D_008731BC, m);
    s->uD38 = 1;
    SP q = Message_MsgDamage_ENM_DAY_MakeSharedPtr_ENM_DAY(mask, p, z);
    InvokeTargetByIdWithFileLine(s->u20, D_009449D0, 0xC10, a->v, q);
    return 1;
}
