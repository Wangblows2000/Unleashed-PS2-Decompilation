#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(const CVector_ENM_DAY& o);
    virtual ~CVector_ENM_DAY() {}
};
extern "C" void func_001F9760(CVector_ENM_DAY* d, const CVector_ENM_DAY* s);
inline CVector_ENM_DAY::CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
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
extern "C" u8 D_0093C430[];
extern "C" Idx D_008731D0;
extern "C" Idx D_008731D4;
extern "C" void* D_008731B8;
extern "C" void* D_00872F48;
extern "C" CVector_ENM_DAY D_007C2DD0;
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
static inline CC_008D38C0 make(Idx k0, Idx k1) {
    s32 a[2];
    a[0] = k0.v;
    a[1] = k1.v;
    CC_008D38C0 t;
    func_008D3890(&t);
    for (u32 i = 0; i < 2; i++) t.set(a[i]);
    return t;
}
struct S { u8 p0[0x20]; u8 u20[0x10]; };
extern "C" u32 func_002A61B0(void* a, const CC_008D38C0& b);
extern "C" SP Message_MsgDamage_ENM_DAY_MakeSharedPtr_ENM_DAY(const u32& m, const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
inline u32 getmask(Idx k0, Idx k1) {
    CC_008D38C0 m;
    m = make(k0, k1);
    return func_002A61B0(D_008731B8, m);
}
extern "C" s32 func_001ED750(void* a, s32 b, s32 c);
extern "C" void InvokeTargetByIdWithFileLine(void* a, void* b, s32 c, s32 d, SP e);
extern "C" void func_008D1A80(S* s) {
    u32 mask = getmask(D_008731D0, D_008731D4);
    CVector_ENM_DAY p(D_007C2DD0);
    CVector_ENM_DAY z(D_007C2DD0);
    s32 v = func_001ED750(D_00872F48, 0, 0);
    SP q = Message_MsgDamage_ENM_DAY_MakeSharedPtr_ENM_DAY(mask, p, z);
    InvokeTargetByIdWithFileLine(s->u20, D_0093C430, 0x3EF, v, q);
}
