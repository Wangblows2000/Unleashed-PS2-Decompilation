#include "common.h"
struct CVector_ENM_DAY {
    f32 x, y, z;
    CVector_ENM_DAY() {}
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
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
extern "C" u8 D_0093D390[];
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
struct G9AD0 { u8 p0[0xD0]; CVector_ENM_DAY vD0; };
struct O8E9AD0 { u8 p0[0x20]; u8 u20[0x500]; u8 u520[0x10]; };
extern "C" G9AD0* D_00872F48;
extern "C" u8 D_0093E7E0[];
extern "C" const CVector_ENM_DAY D_007C2DD0;
extern "C" O8E9AD0* func_00164070(void* p);
extern "C" f32 func_001F94F0(const CVector_ENM_DAY* a, const void* b);
extern "C" s32 func_001ED750(void* p, s32 a, s32 b);
extern "C" u32 func_002A61B0(void* a, const CC_008D38C0& b);
extern "C" SP Message_MsgDamage_ENM_DAY_MakeSharedPtr_ENM_DAY(const u32& m, const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" void InvokeTargetByIdWithFileLine(void* a, void* b, s32 c, s32 d, SP e);
static inline u32 GetMask(Idx k) {
    CC_008D38C0 m;
    m = make(k);
    return func_002A61B0(D_008731BC, m);
}
extern "C" void func_008E9AD0(void* arg) {
    O8E9AD0* o = func_00164070(arg);
    CVector_ENM_DAY t = D_00872F48->vD0;
    if (func_001F94F0(&t, o->u520) <= 2.0f) {
        s32 h = func_001ED750(D_00872F48, 0, 0);
        u32 mask = GetMask(D_008731DC);
        CVector_ENM_DAY b = D_007C2DD0;
        SP q = Message_MsgDamage_ENM_DAY_MakeSharedPtr_ENM_DAY(mask, t, b);
        InvokeTargetByIdWithFileLine(o->u20, D_0093E7E0, 0x2FB, h, q);
    }
}
