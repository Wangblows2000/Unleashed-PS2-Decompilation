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
struct SPD {
    void* px;
    UnkSharedCount pn;
};
struct SP {
    void* px;
    UnkSharedCount pn;
    SP(const SPD& r) : px(r.px), pn(r.pn) {}
};
class CVector_ENM_NIGH;
extern "C" void func_001F94C0(CVector_ENM_NIGH* v);
extern "C" void func_001F9760(CVector_ENM_NIGH* d, const CVector_ENM_NIGH* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH() { func_001F94C0(this); }
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct Hit {
    CVector_ENM_NIGH p;
    CVector_ENM_NIGH n;
    u32 extra[4];
};
struct CC_001FE960 {
    u32 v[4];
    CC_001FE960(s32 n);
};
struct CC_001FE690 {
    u32 v[4];
    CC_001FE690();
};
extern "C" u32 func_001FEE70(const CC_001FE690& a, const CC_001FE960& b);
struct CC_00201FE0 {
    void* px;
    UnkSharedCount pn;
    CC_00201FE0(void* a, void* b, u32 c);
};
struct G { u8 p0[0xC]; void* uC; };
struct Idx { s32 v; };
extern "C" G* D_0077F760[];
extern "C" u8 D_00975590[];
extern "C" Idx D_00873210;
extern "C" u8 D_0097D8F0[];
extern "C" void func_0067D008(void* f, const void* s);
extern "C" void func_0067B560();
struct CC_008EAFF0;
extern "C" void func_008EAFC0(CC_008EAFF0* b);
extern "C" void func_008EAC30(CC_008EAFF0* b, s32 n, s32 v);
struct CC_008EAFF0 {
    u64 w[2];
    CC_008EAFF0();
    void set(s32 n) {
        if ((unsigned long)n >= 0x80) {
            func_0067D008(D_0077F760[0]->uC, D_00975590);
            func_0067B560();
        }
        func_008EAC30(this, n, 1);
    }
} __attribute__((aligned(16)));
static inline CC_008EAFF0 make(Idx k) {
    s32 a[1];
    a[0] = k.v;
    CC_008EAFF0 t;
    func_008EAFC0(&t);
    for (u32 i = 0; i < 1; i++) t.set(a[i]);
    return t;
}
extern "C" u32 func_002A5FC0(const CC_008EAFF0& m);
inline u32 getmask(Idx k) {
    CC_008EAFF0 m;
    m = make(k);
    return func_002A5FC0(m);
}
extern "C" void* D_00872F48;
extern "C" void* func_001ECFA0(void* p);
extern "C" CVector_ENM_NIGH func_001F9D00(void* p);
extern "C" CVector_ENM_NIGH func_001F9C80(void* p);
extern "C" CVector_ENM_NIGH func_001F9CF0(void* p);
extern "C" CVector_ENM_NIGH func_001F93C0(const CVector_ENM_NIGH& v);
extern "C" CVector_ENM_NIGH func_008D29B0(const CVector_ENM_NIGH& v, f32 f);
extern "C" CVector_ENM_NIGH func_008D1D10(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" CVector_ENM_NIGH func_008D0250(CVector_ENM_NIGH* d, const CVector_ENM_NIGH& s);
extern "C" s32 func_002021D0(CC_00201FE0* r, Hit* h, CVector_ENM_NIGH* b, CVector_ENM_NIGH* c, s32 n);
extern "C" CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" f32 func_001F93A0(const CVector_ENM_NIGH& v);
extern "C" void* func_00201C00(u32 a);
extern "C" s32 func_0010BB70(void* p);
extern "C" SPD Message_MsgDamage_ENM_NIGH_MakeSharedPtr_3_ENM_NIGH(const u32& m, const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
extern "C" void func_0010BD30(void* a, void* b, s32 c, s32 d, SP e, f32 f);
extern "C" s32 func_00936E20(u8* self, f32* pf, CVector_ENM_NIGH* p) {
    u32 fl = func_001FEE70(CC_001FE690(), CC_001FE960(15));
    CC_00201FE0 r(func_001ECFA0(D_00872F48), *(void**)(self + 0x230), fl);
    CVector_ENM_NIGH a = func_001F9D00(self + 0xC0);
    CVector_ENM_NIGH d = func_008D1D10(a, func_008D29B0(func_001F9C80(self + 0xC0), *pf));
    Hit h;
    func_008D0250(p, a);
    if (func_002021D0(&r, &h, &a, &d, 1)) {
        *pf = func_001F93A0(func_008D2A00(h.n, a));
        func_008D0250(p, h.n);
        s32 id = func_0010BB70(func_00201C00(h.extra[0]));
        CVector_ENM_NIGH c1(*p);
        CVector_ENM_NIGH c2 = func_008D29B0(func_001F93C0(func_001F9CF0(self + 0xC0)), 3.0f);
        u32 mask = getmask(D_00873210);
        func_0010BD30(self + 0x20, D_0097D8F0, 0x2DC, id, Message_MsgDamage_ENM_NIGH_MakeSharedPtr_3_ENM_NIGH(mask, c1, c2), 0.0f);
        return 1;
    }
    return 0;
}
