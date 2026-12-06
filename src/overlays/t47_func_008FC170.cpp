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
struct MFC170 { f32 m[16]; };
struct OFC170 { u8 p0[0x20]; u8 u20[0xB10 - 0x20]; CVector_ENM_DAY vB10; u8 pB20[0xBC0 - 0xB20]; u8 uBC0[4]; };
struct PFC170 { void* p0; u8 p4[0xC]; u8 u10[4]; };
struct EFC170 { u8 p0[4]; void* p4; };
extern "C" const u32 D_00940C58[];
extern "C" const u32 D_00940C48[];
extern "C" u8 D_00940CD0[];
extern "C" s32 func_008D33A0(void* p, u32 id);
extern "C" EFC170* func_008F9B00(void* m, const u32* id);
extern "C" void func_002F7D40(void* p, MFC170* m, OFC170* o);
extern "C" CVector_ENM_DAY func_001F9D00(const MFC170& m);
extern "C" u32 func_002A61B0(void* a, const CC_008D38C0& b);
extern "C" SP Message_MsgDamage_ENM_DAY_MakeSharedPtr_ENM_DAY(const u32& m, const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
extern "C" void InvokeTargetByIdWithFileLine(void* a, void* b, s32 c, void* d, SP e);
static inline u32 GetMask(Idx k) {
    CC_008D38C0 m;
    m = make(k);
    return func_002A61B0(D_008731BC, m);
}
extern "C" s32 func_008FC170(OFC170* self, PFC170* p) {
    u32 id;
    u32 k = D_00940C58[0];
    s32 found = 0;
    if (!func_008D33A0(p->u10, k)) {
        id = k;
        found = 1;
    } else {
        k = D_00940C48[0];
        if (!func_008D33A0(p->u10, k)) {
            id = k;
            found = 1;
        }
    }
    if (found == 1) {
        MFC170 m;
        func_002F7D40(func_008F9B00(self->uBC0, &id)->p4, &m, self);
        u32 mask = GetMask(D_008731DC);
        CVector_ENM_DAY c = func_001F9D00(m);
        SP q = Message_MsgDamage_ENM_DAY_MakeSharedPtr_ENM_DAY(mask, c, self->vB10);
        InvokeTargetByIdWithFileLine(self->u20, D_00940CD0, 0x221, p->p0, q);
    }
    return 1;
}
