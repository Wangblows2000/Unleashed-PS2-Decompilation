#include "common.h"
class CVector_BEETLE {
public:
    f32 x, y, z;
    CVector_BEETLE(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_BEETLE(const CVector_BEETLE& o);
    virtual ~CVector_BEETLE() {}
};
extern "C" void func_001F9760(CVector_BEETLE* d, const CVector_BEETLE* s);
inline CVector_BEETLE::CVector_BEETLE(const CVector_BEETLE& o) { func_001F9760(this, &o); }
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
extern "C" u8 D_00998D10[];
extern "C" u8 D_009991B0[];
extern "C" Idx D_008731DC;
extern "C" void* D_008731BC;
extern "C" void func_0067D008(void* f, const void* s);
extern "C" void func_0067B560();
struct CC_0098F600;
extern "C" void func_0098F5D0(CC_0098F600* b);
extern "C" void func_0098D2A0(CC_0098F600* b, s32 n, s32 v);
struct CC_0098F600 {
    u64 w[2];
    CC_0098F600();
    void set(s32 n) {
        if ((unsigned long)n >= 0x80) {
            func_0067D008(D_0077F760[0]->uC, D_00998D10);
            func_0067B560();
        }
        func_0098D2A0(this, n, 1);
    }
} __attribute__((aligned(16)));
static inline CC_0098F600 make(Idx k0) {
    s32 a[1];
    a[0] = k0.v;
    CC_0098F600 t;
    func_0098F5D0(&t);
    for (u32 i = 0; i < 1; i++) t.set(a[i]);
    return t;
}
struct S { u8 p0[4]; u16 u4; u8 p6[0x20 - 6]; u8 u20[0x4D0 - 0x20]; u8 u4D0[0x10]; u8 p4E0[0x5A0 - 0x4E0]; u8 u5A0[4]; };
struct X { s32 v; };
class DV : public CVector_BEETLE { public: DV(); };
extern "C" DV func_001F9D00(void* p);
extern "C" u32 func_002A61B0(void* a, const CC_0098F600& b);
extern "C" s32 func_00680488();
extern "C" void func_00995C00(S* s, s32 n);
extern "C" SP Message_MsgDamage_BEETLE_MakeSharedPtr_BEETLE(const u32& m, const CVector_BEETLE& a, const CVector_BEETLE& b);
inline u32 getmask(Idx k0) {
    CC_0098F600 m;
    m = make(k0);
    return func_002A61B0(D_008731BC, m);
}
extern "C" void InvokeTargetByIdWithFileLine(void* a, void* b, s32 c, s32 d, SP e);
struct CO_0098D2F0_0098F3A0 {
    s32 w[3];
    CO_0098D2F0_0098F3A0(const void* name);
    ~CO_0098D2F0_0098F3A0();
};
extern "C" u8 D_009991D0[];
extern "C" SP func_001620C0(void* p, const CO_0098D2F0_0098F3A0& o, f32 f);
extern "C" s32 func_00994200(S* s, X* a) {
    if (s->u4 & 1) return 0;
    CVector_BEETLE p(func_001F9D00(s->u4D0));
    CVector_BEETLE z(0.0f, 0.0f, 0.0f);
    u32 mask = getmask(D_008731DC);
    func_00995C00(s, (func_00680488() % 2) ? 4 : 5);
    {
        SP q = Message_MsgDamage_BEETLE_MakeSharedPtr_BEETLE(mask, p, z);
        InvokeTargetByIdWithFileLine(s->u20, D_009991B0, 0x67, a->v, q);
    }
    func_001620C0(s->u5A0, CO_0098D2F0_0098F3A0(D_009991D0), 0.0f);
    return 1;
}
