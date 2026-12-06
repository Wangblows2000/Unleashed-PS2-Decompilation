#include "common.h"
class CVector_GAIA_2ND {
public:
    f32 x, y, z;
    CVector_GAIA_2ND(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_GAIA_2ND(const CVector_GAIA_2ND& o);
    virtual ~CVector_GAIA_2ND() {}
};
extern "C" void func_001F9760(CVector_GAIA_2ND* d, const CVector_GAIA_2ND* s);
inline CVector_GAIA_2ND::CVector_GAIA_2ND(const CVector_GAIA_2ND& o) { func_001F9760(this, &o); }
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
extern "C" u8 D_0099F1C0[];
extern "C" u8 D_0099D980[];
extern "C" Idx D_008731D0;
extern "C" Idx D_008731D4;
extern "C" void* D_008731B8;
extern "C" void func_0067D008(void* f, const void* s);
extern "C" void func_0067B560();
struct CC_00994640;
extern "C" void func_00994610(CC_00994640* b);
extern "C" void func_00992310(CC_00994640* b, s32 n, s32 v);
struct CC_00994640 {
    u64 w[2];
    CC_00994640();
    void set(s32 n) {
        if ((unsigned long)n >= 0x80) {
            func_0067D008(D_0077F760[0]->uC, D_0099F1C0);
            func_0067B560();
        }
        func_00992310(this, n, 1);
    }
} __attribute__((aligned(16)));
static inline CC_00994640 make(Idx k0, Idx k1) {
    s32 a[2];
    a[0] = k0.v;
    a[1] = k1.v;
    CC_00994640 t;
    func_00994610(&t);
    for (u32 i = 0; i < 2; i++) t.set(a[i]);
    return t;
}
struct S { u8 p0[4]; u16 u4; u8 p6[0x20 - 6]; u8 u20[0x4D0 - 0x20]; u8 u4D0[0x10]; };
struct X { s32 v; };
class DV : public CVector_GAIA_2ND { public: DV(); };
extern "C" DV func_001F9D00(void* p);
extern "C" u32 func_002A61B0(void* a, const CC_00994640& b);
extern "C" SP Message_MsgDamage_GAIA_2ND_MakeSharedPtr_GAIA_2ND(const u32& m, const CVector_GAIA_2ND& a, const CVector_GAIA_2ND& b);
inline u32 getmask(Idx k0, Idx k1) {
    CC_00994640 m;
    m = make(k0, k1);
    return func_002A61B0(D_008731B8, m);
}
extern "C" void InvokeTargetByIdWithFileLine(void* a, void* b, s32 c, s32 d, SP e);
extern "C" s32 func_009866D0(S* s, X* a) {
    if (s->u4 & 1) return 0;
    CVector_GAIA_2ND p(func_001F9D00(s->u4D0));
    CVector_GAIA_2ND z(0.0f, 0.0f, 0.0f);
    u32 mask = getmask(D_008731D0, D_008731D4);
    {
        SP q = Message_MsgDamage_GAIA_2ND_MakeSharedPtr_GAIA_2ND(mask, p, z);
        InvokeTargetByIdWithFileLine(s->u20, D_0099D980, 0x486, a->v, q);
    }
    return 1;
}
