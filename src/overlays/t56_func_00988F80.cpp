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
class CVector_GAIA_2ND {
public:
    f32 x, y, z;
    CVector_GAIA_2ND(const CVector_GAIA_2ND& o) { func_001F9760(this, &o); }
    CVector_GAIA_2ND(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_GAIA_2ND() {}
};
struct Idx { s32 v; Idx(s32 x) : v(x) {} };
struct FILEX { u8 p[0xC]; void* err; };
extern FILEX* D_0077F760[];
extern "C" char D_0099F1C0[];
extern "C" void func_0067D008(void*, const char*);
extern "C" void func_0067B560(void);
struct CC_00994640;
extern "C" void func_00994610(CC_00994640*);
extern "C" void func_00992310(CC_00994640*, u32, s32);
struct CC_00994640 {
    u64 w[2];
    CC_00994640();
    void set(u32 n) {
        if (n >= 0x80) {
            func_0067D008(D_0077F760[0]->err, D_0099F1C0);
            func_0067B560();
        }
        func_00992310(this, n, 1);
    }
} __attribute__((aligned(16)));
static inline CC_00994640 make1(long k) {
    u32 a[1];
    a[0] = k;
    CC_00994640 t;
    func_00994610(&t);
    for (u32 i = 0; i < 1; i++) t.set(a[i]);
    return t;
}
static inline CC_00994640 make2(long k, long l) {
    u32 a[2];
    a[0] = k;
    a[1] = l;
    CC_00994640 t;
    func_00994610(&t);
    for (u32 i = 0; i < 2; i++) t.set(a[i]);
    return t;
}
struct W1 {
    CC_00994640 b;
    W1(Idx k) { b = make1(k.v); }
};
struct W2 {
    CC_00994640 b;
    W2(Idx k, Idx l) { b = make2(k.v, l.v); }
};
struct CO_00994210_00994490 {
    u32 w[3];
    CO_00994210_00994490() { u32* p = w; for (u32 i = 0; i < 3; i++) p[i] = 0; }
    void assign(const char* s);
    ~CO_00994210_00994490();
};
extern "C" void func_00994210(CO_00994210_00994490*, const char*);
inline void CO_00994210_00994490::assign(const char* s) { func_00994210(this, s); }
struct M { u8 b[0x40]; };
struct O {
    u8 p0[4]; u16 u4; u8 p1[0x20 - 6]; u8 u20[4];
    u8 p2[0x4D0 - 0x24]; M m4D0;
};
extern "C" char D_0099D980[];
extern "C" char D_0099D9D0[];
extern "C" char D_0099D9E0[];
extern "C" char D_0099D9F0[];
extern "C" char D_0099DA00[];
extern Idx D_008731D0;
extern Idx D_008731D4;
extern Idx D_008731DC;
extern void* D_008731B8;
extern "C" void* D_00872F48;
extern "C" CVector_GAIA_2ND func_001F9D00(const M&);
extern "C" u32 func_002A61B0(void*, const CC_00994640&);
extern "C" SPD func_009928C0(const u32&, const s32&, const CVector_GAIA_2ND&, const CVector_GAIA_2ND&, const CO_00994210_00994490&);
extern "C" void* func_001ED750(void*, s32, s32);
extern "C" void InvokeTargetByIdWithFileLine(void*, const char*, s32, void*, SPB);
static inline const CVector_GAIA_2ND& Ref(const CVector_GAIA_2ND& v) { return v; }
extern "C" s32 func_00988F80(O* s, s32 mode) {
    if (s->u4 & 1) return 0;
    CVector_GAIA_2ND a(Ref(func_001F9D00(s->m4D0)));
    CVector_GAIA_2ND b(0.0f, 0.0f, 0.0f);
    u32 mask = func_002A61B0(D_008731B8, W2(D_008731D0, D_008731D4).b);
    mask = func_002A61B0((void*)mask, W1(D_008731DC).b);
    s32 one = 1;
    CO_00994210_00994490 str;
    switch (mode) {
    case 0: str.assign(D_0099D9D0); break;
    case 1: str.assign(D_0099D9E0); break;
    case 2: str.assign(D_0099D9F0); break;
    case 3: str.assign(D_0099DA00); break;
    default: str.assign(D_0099D9D0); break;
    }
    InvokeTargetByIdWithFileLine(s->u20, D_0099D980, 0x8BB, func_001ED750(D_00872F48, 0, 0), func_009928C0(mask, one, a, b, str));
    return 1;
}
