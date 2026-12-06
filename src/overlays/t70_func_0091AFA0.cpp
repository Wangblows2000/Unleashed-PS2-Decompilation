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
    template <class Y> UnkSharedPtr(const Y& r) : px(r.px), pn(r.pn) {}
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
struct Obj91AFA0 { u8 pad[0x20]; f32 f20; };
struct UnkSharedPtrD { Obj91AFA0* px; UnkSharedCount pn; ~UnkSharedPtrD() {} };
extern "C" void func_001F9760(void* d, const void* s);
extern "C" void func_001F94C0(void* d);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY() { func_001F94C0(this); }
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
struct Q91AFA0 { f32 x, y, z, w; Q91AFA0() {} Q91AFA0(const Q91AFA0& o) { x = o.x; y = o.y; z = o.z; w = o.w; } Q91AFA0& operator=(const Q91AFA0& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; } };
struct M91AFA0 { f32 m[16]; };
struct V4_91AFA0 { f32 a, b, c, d; V4_91AFA0(f32 p, f32 q, f32 r, f32 s) : a(p), b(q), c(r), d(s) {} };
struct CO_008D2510_008D3660 { u32 unk0, unk4, unk8; CO_008D2510_008D3660(const char* s); ~CO_008D2510_008D3660(); };
extern "C" {
extern void* D_00872F58;
extern void* D_00872FA4;
extern f32 D_00946BD0[];
extern f32 D_00946BD8[];
extern f32 D_00946BE0[];
extern f32 D_00946BE8[];
extern char D_009446B0[];
extern u8 D_009446D0[];
extern void* D_00872F48;
void* func_00552A30(void* pool, u32 n, s32 tag);
}
class CC_hkpCapsuleShape {
public:
    char pad[0x40];
    CC_hkpCapsuleShape(const V4_91AFA0& a, const V4_91AFA0& b, f32 f);
    void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x26);
        *(u16*)((u8*)p + 4) = n;
        return p;
    }
};
struct S_0091AFA0 {
    u8 pad0[0x4D0];
    u8 m4D0[0x520 - 0x4D0];
    CVector_ENM_DAY v520;
    Q91AFA0 q530;
    u8 pad540[0x5DC - 0x540];
    void* p5DC;
    u8 pad5E0[0x60C - 0x5E0];
    s32 i60C;
    s32 i610;
    f32 f614;
    u8 pad618[0x620 - 0x618];
    s32 i620;
    u8 pad624[0x630 - 0x624];
    CVector_ENM_DAY v630;
    CVector_ENM_DAY v640;
    CVector_ENM_DAY v650;
    CVector_ENM_DAY v660;
    CVector_ENM_DAY v670;
    CVector_ENM_DAY v680;
    u32 i690;
    u32 i694;
    f32 f698;
    f32 f69C;
    s32 i6A0;
};
extern "C" {
CVector_ENM_DAY func_008CF260(CVector_ENM_DAY* d, const CVector_ENM_DAY& v);
CVector_ENM_DAY func_0091AAB0(void* s);
UnkSharedPtrD Message_MsgGetGroundInfo_ENM_DAY_MakeSharedPtr_ENM_DAY();
s32 func_001ED750(void* p, s32 a, s32 b);
void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, s32 c, UnkSharedPtr sp);
Q91AFA0 func_001F90B0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b, const CVector_ENM_DAY& c);
M91AFA0 func_001FA1B0(const Q91AFA0& q);
CVector_ENM_DAY func_001FA620(const M91AFA0& m, const CVector_ENM_DAY& v);
void func_001F92E0(CVector_ENM_DAY* v, const CVector_ENM_DAY& w);
f32 func_001F94F0(const CVector_ENM_DAY* a, const CVector_ENM_DAY* b);
void func_0023AD20(void* s);
s32 func_0023AD70(void* s, const CO_008D2510_008D3660& n, void* e, void* d, void* m);
void func_0091A050(void* s);
CVector_ENM_DAY func_008D0AE0(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_008CF250(const CVector_ENM_DAY& v, f32 f);
CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
CVector_ENM_DAY func_001F93C0(const CVector_ENM_DAY& v);
void func_001F94D0(CVector_ENM_DAY* v, f32 f);
CVector_ENM_DAY func_001F9310(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
Q91AFA0 func_001F8E60(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b, const CVector_ENM_DAY& c);
Q91AFA0 func_001F8930(const Q91AFA0& q, f32 f);
Q91AFA0 func_001F8550(const Q91AFA0& a, const Q91AFA0& b);
Q91AFA0 func_001F8890(const Q91AFA0& q);
void func_0091B730(void* s);
}
inline Q91AFA0 operator*(const Q91AFA0& q, f32 f) { return func_001F8930(q, f); }
inline Q91AFA0 operator+(const Q91AFA0& a, const Q91AFA0& b) { return func_001F8550(a, b); }
inline CC_hkpCapsuleShape* MakeFx(S_0091AFA0* s) { return new CC_hkpCapsuleShape(V4_91AFA0(0.0f, 0.2f * s->f614, 0.0f, 0.0f), V4_91AFA0(0.0f, 0.8f * s->f614, 0.0f, 0.0f), 0.3f * s->f614); }
inline void LoadMot(S_0091AFA0* s, const char* n) { s->i620 = func_0023AD70(s, CO_008D2510_008D3660(n), s->p5DC, D_00872FA4, s->m4D0); }
extern "C" void func_0091AFA0(S_0091AFA0* s) {
    func_008CF260(&s->v630, s->v640);
    func_008CF260(&s->v640, func_0091AAB0(s));
    Q91AFA0 q = func_001F90B0(CVector_ENM_DAY(0.0f, 0.0f, -1.0f), s->v680, CVector_ENM_DAY(0.0f, 1.0f, 0.0f));
    func_001F92E0(&s->v640, func_001FA620(func_001FA1B0(q), s->v650));
    if (func_001F94F0(&s->v640, &s->v520) < 5.0f) s->i6A0 = 1;
    if (s->i6A0 == 0) {
        if (s->i694 == 0xC) {
            s->f698 = 0.3f;
            s->f69C = 0.08f;
            func_0023AD20(s);
            s->p5DC = MakeFx(s);
            LoadMot(s, D_009446B0);
            func_0091A050(s);
        }
        if (s->i694 >= 8 && s->i694 < 0x27) {
            func_008CF260(&s->v670, s->v660);
            CVector_ENM_DAY dir = func_008D0AE0(s->v640, s->v630);
            dir.y = 0.0f;
            CVector_ENM_DAY t;
            UnkSharedPtrD sp = Message_MsgGetGroundInfo_ENM_DAY_MakeSharedPtr_ENM_DAY();
            InvokeTargetByIdWithFileLine((u8*)s + 0x20, D_009446D0, 0x1CA, func_001ED750(D_00872F48, 0, 0), sp);
            Obj91AFA0* o = sp.px;
            if (o->f20 < 0.0f) o->f20 = 0.0f;
            func_008CF260(&t, func_008D0870(s->v640, func_008CF250(dir, 2.5f)));
            t.y = t.y + (-1.0f - sp.px->f20);
            CVector_ENM_DAY dd = func_008D0AE0(t, s->v520);
            func_008CF260(&dd, func_001F93C0(dd));
            f32 k = 0.8f;
            if (s->i610 >= 0) {
                CVector_ENM_DAY p(s->i60C ? 0.5f : -0.5f, 0.0f, 0.0f);
                Q91AFA0 r = func_001F90B0(CVector_ENM_DAY(0.0f, 0.0f, -1.0f), s->v680, CVector_ENM_DAY(0.0f, 1.0f, 0.0f));
                func_008CF260(&p, func_001FA620(func_001FA1B0(r), p));
                f32 b = (f32)s->i610 / 16.0f;
                func_008CF260(&dd, func_008D0870(func_008CF250(func_001F93C0(dd), 1.0f - b), func_008CF250(func_001F93C0(p), b)));
                k = k * (1.0f - b);
                s->i610--;
            } else {
                k = k * (1.0f - (f32)(s->i694 - 8) / 30.0f);
            }
            func_001F94D0(&dd, s->f69C);
            func_008CF260(&s->v660, func_008D0870(s->v670, dd));
            func_008CF260(&s->v660, func_001F93C0(s->v660));
            func_001F94D0(&s->v660, s->f698);
            CVector_ENM_DAY cr = func_001F9310(s->v670, dd);
            Q91AFA0 cur(s->q530);
            Q91AFA0 tgt = func_001F8E60(CVector_ENM_DAY(0.0f, 1.0f, 0.0f), dd, cr);
            s->q530 = func_001F8890(cur * (1.0f - k) + tgt * k);
        }
    }
    s->i694++;
    if (--s->i690 == 0) func_0091B730(s);
}
