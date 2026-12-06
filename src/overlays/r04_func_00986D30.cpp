#include "common.h"
#ifndef DEF_W8_SP
#define DEF_W8_SP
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
    void weak_add_ref() { ++weak_count_; }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    UnkSharedCount() : pi_(0) {}
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
    UnkSharedCount& operator=(const UnkSharedCount& r) {
        UnkSpCountedBase* tmp = r.pi_;
        if (tmp != pi_) {
            if (tmp != 0) tmp->add_ref_copy();
            if (pi_ != 0) pi_->release();
            pi_ = tmp;
        }
        return *this;
    }
    void swap(UnkSharedCount& r) {
        UnkSpCountedBase* tmp = r.pi_;
        r.pi_ = pi_;
        pi_ = tmp;
    }
};
template <class T> inline void unk_swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr() : px(0), pn() {}
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
    UnkSharedPtr(void* p, const UnkSharedCount& c) : px(p), pn(c) {}
    UnkSharedPtr& operator=(const UnkSharedPtr& r) {
        px = r.px;
        pn = r.pn;
        return *this;
    }
    void swap(UnkSharedPtr& o) {
        unk_swap(px, o.px);
        pn.swap(o.pn);
    }
    void reset() { UnkSharedPtr().swap(*this); }
};
#endif
extern "C" u8 D_0077F760[];
extern "C" char D_0099AC60[];
extern "C" void func_0067D008(void*, const char*);
extern "C" void func_0067B560();
struct Idx { s32 v; Idx(s32 x) : v(x) {} };
struct CC_0098D1D0;
extern "C" void func_0098D1A0(CC_0098D1D0*);
extern "C" void func_0098B630(CC_0098D1D0*, unsigned long, s32);
struct CC_0098D1D0 {
    u64 w[2];
    CC_0098D1D0();
    void setr(const s32& n) {
        if ((unsigned long)n >= 0x80) {
            func_0067D008(*(void**)(*(u8**)D_0077F760 + 0xC), D_0099AC60);
            func_0067B560();
        }
        func_0098B630(this, n, 1);
    }
    void set(unsigned long n) {
        if (n >= 0x80) {
            func_0067D008(*(void**)(*(u8**)D_0077F760 + 0xC), D_0099AC60);
            func_0067B560();
        }
        func_0098B630(this, n, 1);
    }
} __attribute__((aligned(16)));
static inline CC_0098D1D0 makeBits1(Idx a) {
    s32 arr[1];
    arr[0] = a.v;
    CC_0098D1D0 t;
    func_0098D1A0(&t);
    for (u32 i = 0; i < 1; i++) t.setr(arr[i]);
    return t;
}
static inline CC_0098D1D0 makeBits2(Idx a, Idx b) {
    s32 arr[2];
    arr[0] = a.v;
    arr[1] = b.v;
    CC_0098D1D0 t;
    func_0098D1A0(&t);
    for (u32 i = 0; i < 2; i++) t.set(arr[i]);
    return t;
}
struct Bits {
    CC_0098D1D0 m;
    Bits(Idx a) { m = makeBits1(a); }
    Bits(Idx a, Idx b) { m = makeBits2(a, b); }
};
class CVector_DRAGOON {
public:
    f32 x, y, z;
    virtual ~CVector_DRAGOON() {}
};
extern "C" s32 D_008731D0;
extern "C" s32 D_008731D4;
extern "C" s32 D_008731E0;
extern "C" s32 D_00873200;
extern "C" s32 D_008731B8;
extern "C" char D_0099A2F0[];
extern "C" char D_0099A2D0[];
extern "C" s32 func_0098C200(void* p, const char* a);
extern "C" CVector_DRAGOON func_009858E0(void*, void*);
extern "C" void Vec3_Normalize(CVector_DRAGOON*);
extern "C" s32 func_002A5FC0(const CC_0098D1D0&);
extern "C" s32 func_002A64D0(s32);
extern "C" s32 func_002A61B0(s32, const CC_0098D1D0&);
extern "C" void func_002F37D0(void*);
extern "C" UnkSharedPtr Message_MsgDamage_DRAGOON_MakeSharedPtr_DRAGOON(s32*, void*, CVector_DRAGOON*);
extern "C" void InvokeTargetByIdWithFileLine(void*, const char*, s32, s32, UnkSharedPtr);
struct A1 { s32 u0; u8 p4[0xC]; u8 u10[4]; };
struct S {
    u8 p0[4]; u16 h4; u8 p6[0x20 - 6]; u8 u20[0x9B0 - 0x20]; s32 w9B0; u8 p9B4[0xB20 - 0x9B4]; u8 uB20[0xF00 - 0xB20];
    u8 uF00[0xF38 - 0xF00]; s32 wF38; u8 pF3C[0x1040 - 0xF3C]; u8 u1040[4];
};
extern "C" s32 func_00986D30(S* s, A1* a) {
    if (s->h4 & 1) return 0;
    if (!func_0098C200(a->u10, D_0099A2F0)) {
    s->w9B0 = 1;
    u8* f = s->uF00;
    CVector_DRAGOON v = func_009858E0(s->u1040, f);
    Vec3_Normalize(&v);
    v.y = 0.0f;
    s32 x = func_002A64D0(func_002A5FC0(Bits(Idx(D_008731D0)).m));
    x = func_002A61B0(D_008731B8, Bits(Idx(D_008731D0), Idx(D_008731D4)).m);
    x = func_002A61B0(x, Bits(Idx(D_008731E0), Idx(D_00873200)).m);
    func_002F37D0(s->uB20);
    {
        UnkSharedPtr r = Message_MsgDamage_DRAGOON_MakeSharedPtr_DRAGOON(&x, f, &v);
        InvokeTargetByIdWithFileLine(s->u20, D_0099A2D0, 0x4A3, a->u0, r);
    }
    s->wF38 = 1;
    return 1;
    }
    s->w9B0 = -1;
    return 0;
}
