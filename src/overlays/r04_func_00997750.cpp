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
extern "C" s32 D_008731D8;
extern "C" s32 D_008731FC;
extern "C" s32 D_008731B8;
extern "C" s32 D_00874438;
extern "C" void* D_00872F48;
extern "C" char D_0099BCA0[];
extern "C" CVector_DRAGOON func_009858E0(void*, void*);
extern "C" void Vec3_Normalize(CVector_DRAGOON*);
extern "C" void func_001F94D0(CVector_DRAGOON*, f32);
extern "C" s32 func_002A5FC0(const CC_0098D1D0&);
extern "C" s32 func_002A64D0(s32);
extern "C" s32 func_002A61B0(s32, const CC_0098D1D0&);
extern "C" UnkSharedPtr Message_MsgDamage_DRAGOON_MakeSharedPtr_3_DRAGOON(s32*, void*, CVector_DRAGOON*);
extern "C" void InvokeTargetByIdWithFileLine(void*, const char*, s32, s32, UnkSharedPtr);
extern "C" s32 func_001ED750(void*, s32, s32);
struct A1 { s32 u0; };
struct PE74 { u8 p0[0xBE8]; f32 fBE8; u8 pBEC[0x1040 - 0xBEC]; u8 u1040[4]; };
class S {
public:
    u8 p0[4]; u16 h4; u8 p6[0x1C - 6];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38();
    u8 u20[0x520 - 0x20]; u8 u520[0xE74 - 0x520]; PE74* pE74;
};
extern "C" s32 func_00997750(S* s, A1* a) {
    if (s->h4 & 1) return 0;
    s32 x = func_002A64D0(func_002A5FC0(Bits(Idx(D_008731D0)).m));
    x = func_002A61B0(D_008731B8, Bits(Idx(D_008731D0), Idx(D_008731D4)).m);
    x = func_002A61B0(x, Bits(Idx(D_008731D8), Idx(D_008731FC)).m);
    CVector_DRAGOON v = func_009858E0(s->pE74->u1040, s->u520);
    Vec3_Normalize(&v);
    v.y = 0.0f;
    func_001F94D0(&v, s->pE74->fBE8);
    {
        UnkSharedPtr r = Message_MsgDamage_DRAGOON_MakeSharedPtr_3_DRAGOON(&x, s->pE74->u1040, &v);
        InvokeTargetByIdWithFileLine(s->u20, D_0099BCA0, 0xB8, a->u0, r);
    }
    if (a->u0 == func_001ED750(D_00872F48, 0, 0)) {
        D_00874438 = 1;
    } else {
        s->v38();
    }
    return 1;
}
