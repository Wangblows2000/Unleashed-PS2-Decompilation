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
struct SpObj { void* px; UnkSharedCount pn; };
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr(void* p, const UnkSharedCount& c) : px(p), pn(c) {}
};
struct SPB : UnkSharedPtr { SPB(const SpObj& r) : UnkSharedPtr(r.px, r.pn) {} };
extern "C" void func_001F9760(void*, const void*);
class CVector_LANCER {
public:
    f32 x, y, z;
    CVector_LANCER(const CVector_LANCER& o) { func_001F9760(this, &o); }
    CVector_LANCER(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_LANCER() {}
};
static inline const CVector_LANCER& Ref(const CVector_LANCER& v) { return v; }
extern "C" u8 D_0077F760[];
extern "C" char D_0099F290[];
extern "C" char D_0099F380[];
extern "C" void func_0067D008(void*, const char*);
extern "C" void func_0067B560();
struct Idx { s32 v; };
extern "C" Idx D_008731DC;
extern "C" void* D_008731BC;
struct CC_00996B20;
extern "C" void func_00996AF0(CC_00996B20*);
extern "C" void func_00993AF0(CC_00996B20*, unsigned long, s32);
struct CC_00996B20 {
    u64 w[2];
    CC_00996B20();
    void set(const s32& n) {
        if ((unsigned long)n >= 0x80) {
            func_0067D008(*(void**)(*(u8**)D_0077F760 + 0xC), D_0099F290);
            func_0067B560();
        }
        func_00993AF0(this, n, 1);
    }
} __attribute__((aligned(16)));
static inline CC_00996B20 makeBits1(Idx a) {
    s32 arr[1];
    arr[0] = a.v;
    CC_00996B20 t;
    func_00996AF0(&t);
    for (u32 i = 0; i < 1; i++) t.set(arr[i]);
    return t;
}
struct W1 {
    CC_00996B20 b;
    W1(Idx k) { b = makeBits1(k); }
};
struct M { u8 b[0x40]; };
struct O { u8 p0[4]; u16 u4; u8 p6[0x20 - 6]; u8 u20[0x4D0 - 0x20]; M m4D0; u8 p1[0x5CC - 0x510]; s32 u5CC; };
extern "C" CVector_LANCER func_001F9D00(const M&);
extern "C" u32 func_002A61B0(void*, const CC_00996B20&);
extern "C" s32 func_00680488();
extern "C" void func_0099ACB0(O*, s32);
extern "C" SpObj Message_MsgDamage_LANCER_MakeSharedPtr_LANCER(const u32&, const CVector_LANCER&, const CVector_LANCER&);
extern "C" void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, u32 c, SPB sp);
extern "C" s32 func_0099A2A0(O* s, u32* p) {
    if (s->u4 & 1) return 0;
    if (s->u5CC != 0) {
    u32 mask;
    CVector_LANCER a(Ref(func_001F9D00(s->m4D0)));
    CVector_LANCER z(0.0f, 0.0f, 0.0f);
    mask = func_002A61B0(D_008731BC, W1(D_008731DC).b);
    func_0099ACB0(s, func_00680488() % 2 ? 4 : 5);
    InvokeTargetByIdWithFileLine(s->u20, D_0099F380, 0x1BD, *p, Message_MsgDamage_LANCER_MakeSharedPtr_LANCER(mask, a, z));
    }
    return 1;
}
