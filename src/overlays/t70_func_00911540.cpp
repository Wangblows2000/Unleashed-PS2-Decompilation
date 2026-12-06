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
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr() : px(0), pn() {}
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
    template <class Y> UnkSharedPtr(const Y& r) : px(r.px), pn(r.pn) {}
};
#endif
struct UnkObjD {};
struct UnkSharedPtrD {
    UnkObjD* px;
    UnkSharedCount pn;
};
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
typedef CVector_ENM_DAY V;
struct S_00911540 {
    u8 pad0[0x20];
    u8 m20[0x500];
    V v520;
    u8 pad530[0xA88 - 0x530];
    f32 fA88;
    u8 padA8C[0xAF0 - 0xA8C];
    V vAF0;
    V vB00;
    u8 padB10[8];
    f32 fB18;
    u8 padB1C[4];
    V vB20;
    u8 padB30[8];
    f32 fB38;
    u8 padB3C[4];
    V vB40;
    V vB50;
    u8 padB60[0xB84 - 0xB60];
    f32 fB84;
    u8 padB88[0xB98 - 0xB88];
    s32 iB98;
};
extern "C" {
extern f32 D_0087296C;
extern f32 D_00872970;
extern f32 D_00872974;
extern f32 D_00872978;
extern f32 D_0087297C;
extern f32 D_00872980;
extern f32 D_00872984;
extern f32 D_00872988;
extern f32 D_0087298C;
extern void* D_00872F48;
extern u8 D_00943E30[];
f32 func_001F93A0(const V& v);
f32 func_001F9300(const V& a, const V& b);
void func_001F94D0(V* v, f32 f);
void func_001F92E0(V* v, const V& w);
void func_001F92F0(V* v, const V& w);
V func_008CF260(V* d, const V& v);
V func_008CF250(const V& v, f32 f);
V func_001F93C0(const V& v);
V func_008D0870(const V& a, const V& b);
V func_008D0AE0(const V& a, const V& b);
s32 func_001ED750(void* p, s32 a, s32 b);
void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, s32 c, UnkSharedPtr sp);
UnkSharedPtrD Message_MsgGetMaxVelocity_ENM_DAY_MakeSharedPtr_ENM_DAY(f32* t);
UnkSharedPtrD Message_MsgGetVelocity_ENM_DAY_MakeSharedPtr_ENM_DAY(V* v);
void func_00912CB0(S_00911540* s);
V func_00911040(S_00911540* s, V v);
}
extern "C" f32 fabsf(f32);
extern "C" void func_00911540(S_00911540* s) {
    if (s->iB98 == 0) return;
    V a = func_008CF250(func_001F93C0(s->vB00), func_001F9300(s->vB00, s->vB50));
    V b = func_008CF250(func_001F93C0(s->vB00), func_001F9300(s->vB00, s->vB40));
    V c;
    V d = func_008D0AE0(s->vB50, a);
    V e = func_008D0AE0(s->vB40, b);
    V f;
    {
        V g(e);
        f32 k = D_00872980;
        V h;
        if (func_001F93A0(g) < D_0087296C) {
            func_001F94C0(&h);
            k += D_00872978;
        } else if (func_001F9300(g, d) >= 0.0f) {
            if (func_001F93A0(g) < D_00872988) {
                f32 gl = func_001F93A0(g);
                f32 dl = func_001F93A0(d);
                if (gl <= dl * (dl / D_00872980) / 2.0f) {
                    func_001F94C0(&h);
                    k = dl * dl / (2.0f * gl);
                } else {
                    func_008CF260(&h, g);
                    func_001F94D0(&h, D_0087298C);
                }
            } else {
                func_008CF260(&h, g);
                func_001F94D0(&h, D_00872970);
            }
        } else {
            func_008CF260(&h, g);
            func_001F94D0(&h, D_00872974);
            k += D_0087297C;
        }
        if (func_001F93A0(h) > D_00872984) {
            func_008CF260(&h, func_008CF250(func_001F93C0(h), D_00872984));
        }
        func_001F94D0(&d, 1.0f - k);
        func_008CF260(&f, func_008D0870(h, d));
    }
    {
        f32 t = 0.0f;
        V v;
        s32 r = func_001ED750(D_00872F48, 0, 0);
        InvokeTargetByIdWithFileLine(s->m20, D_00943E30, 0x344, r, Message_MsgGetMaxVelocity_ENM_DAY_MakeSharedPtr_ENM_DAY(&t));
        InvokeTargetByIdWithFileLine(s->m20, D_00943E30, 0x345, r, Message_MsgGetVelocity_ENM_DAY_MakeSharedPtr_ENM_DAY(&v));
        v.y = 0.0f;
        f32 m = s->fB18 * (1.0f - 0.1f * (func_001F93A0(v) / t));
        func_008CF260(&a, V(0.0f, 0.0f, s->fB38));
        func_008CF260(&b, V(0.0f, 0.0f, m - s->vB20.z));
        V p(b);
        V q(a);
        V u(a);
        f32 w = 0.01f;
        V o;
        f32 ad = fabsf(s->fA88);
        if (func_001F93A0(p) >= 2.0f + ad) {
            func_008CF260(&o, func_008CF250(func_001F93C0(p), 0.3f));
        } else {
            if (func_001F93A0(p) < 0.5f) {
                func_001F94C0(&o);
                w += 0.9f;
                func_00912CB0(s);
            } else {
                func_008CF260(&o, func_008CF250(func_001F93C0(p), 0.1f));
                if (func_001F9300(p, a) >= 0.0f) {
                    if (func_001F93A0(b) < 0.2f && func_001F93A0(b) > func_001F93A0(a)) {
                        func_008CF260(&q, func_008CF250(func_001F93C0(a), 0.2f));
                    }
                } else {
                    w += 0.5f;
                }
            }
            func_001F94D0(&u, w);
            func_001F92F0(&o, u);
        }
        func_008CF260(&c, func_008D0870(q, o));
        func_001F92E0(&c, s->vB20);
        func_008CF260(&c, func_00911040(s, c));
        func_001F92E0(&c, s->vAF0);
        func_008CF260(&c, func_008CF250(func_001F93C0(s->vB00), func_001F9300(s->vB00, func_008D0AE0(c, s->v520))));
    }
    func_008CF260(&s->vB40, func_008D0870(f, func_008CF250(c, s->fB84)));
}
