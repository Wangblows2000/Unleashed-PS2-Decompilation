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
struct UnkObjD {};
struct UnkSharedPtrD {
    UnkObjD* px;
    UnkSharedCount pn;
};
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    CVector_ENM_DAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector_ENM_DAY(const CVector_ENM_DAY& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_DAY() {}
};
struct F3 { f32 x, y, z; F3(const CVector_ENM_DAY& v) : x(v.x), y(v.y), z(v.z) {} };
struct M925820 { f32 m[16]; };
struct F8 { f32 a; s32 b; };
struct Snd { u8 on; u8 pad[3]; void* p4; };
struct Mgr6F8 { u8 pad[0x6F8]; void* p6F8; };
struct S_00925820 {
    u8 pad0[0x20];
    u8 m20[0x4D0 - 0x20];
    u8 m4D0[0x594 - 0x4D0];
    void* p594;
    u8 pad598[0x9A8 - 0x598];
    s32 i9A8;
    u8 pad9AC[0xA14 - 0x9AC];
    f32 fA14;
    f32 fA18;
    f32 fA1C;
    f32 fA20;
    u8 padA24[0xA80 - 0xA24];
    void* pA80;
    u8 padA84[0xC80 - 0xA84];
    s32 iC80;
    s32 iC84;
    u8 padC88[0xCC8 - 0xC88];
    f32 fCC8;
    u8 padCCC[0x15E0 - 0xCCC];
    s32 tab[2][2];
    u8 pad15F0[0x1654 - 0x15F0];
    s32 i1654;
    u8 pad1658[0x170C - 0x1658];
    s32 i170C;
};
extern "C" {
extern void* D_00873234;
extern s8 D_00873F90;
extern u8 D_00948170[];
extern u8 D_00948A10[];
extern Snd* D_00873264;
extern s8 D_00873F94;
extern u8 D_009481A0[];
extern u8 D_00948A00[];
extern void* const D_0093C050[];
extern Mgr6F8* D_00872CE8;
extern void* D_00872F48;
extern u8 D_009449D0[];
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_002C2510(void* p);
void func_002C2570(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
f32 func_00238420(void* p);
void func_002AFBD0(void* e, s32 h);
void func_0039CCF0(void* p, const void* name, void* out, void* a);
void func_001FA090(void* m, f32 a, f32 b, f32 c);
s32 func_002AF780(void* e, s32 id, void* m, s32 b, s32 c);
CVector_ENM_DAY func_001F9D00(const void* p);
s32 func_002C5D30(s32 id, F3* v, s32 a, s32 b, f32 f);
void func_002C5000(void* p, s32 h, s32 a, s32 b);
CVector_ENM_DAY func_008D0870(const CVector_ENM_DAY& a, const CVector_ENM_DAY& b);
void func_00921910(void* s, CVector_ENM_DAY a, CVector_ENM_DAY b, s32 c, s32 d, f32 e, f32 f);
void func_00298E00(void* p, s32 h, F8 f);
void func_00298C50(void* p, s32 h, s32 a);
void func_00922790(void* s);
UnkSharedPtrD Message_MsgEnablePlayerPad_ENM_DAY_MakeSharedPtr_ENM_DAY(const bool& b);
s32 func_001ED750(void* p, s32 a, s32 b);
void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, s32 c, UnkSharedPtr sp);
}
inline F3 ToF3(const void* p) { return F3(func_001F9D00(p)); }
inline void* GetEff() {
    if (!D_00873234) {
        if (!D_00873F90) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_00948A10);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
inline Snd* GetSnd() {
    if (!D_00873264) {
        if (!D_00873F94) {
            func_002C2510(D_009481A0);
            func_00539F80(D_009481A0, (void*)func_002C2570, D_00948A00);
            D_00873F94 = 1;
        }
        D_00873264 = (Snd*)D_009481A0;
    }
    return D_00873264;
}
extern "C" void func_00925820(S_00925820* s) {
    f32 t = func_00238420(s->pA80);
    f32 r = (t - s->fA14) / (10.0f + s->fA20 - s->fA14);
    f32 d = s->fA20 - s->fA1C;
    if (s->iC80 != 0) {
        s->fCC8 = t - (s->fA1C + d * r);
        s->fA1C = s->fA18 + r * (d - (s->fA20 - s->fA18) / 2.0f);
    }
    switch (s->i9A8) {
    case 0:
        if (t >= s->fA20) s->i9A8++;
        break;
    case 1:
        if (t - s->fCC8 >= s->fA20) {
            s->iC80 = 0;
            s->iC84 = 0;
            for (s32 i = 0; i < 2; i++) {
                for (s32 j = 0; j < 2; j++) {
                    if (s->tab[i][j] >= 0) {
                        func_002AFBD0(GetEff(), s->tab[i][j]);
                        s->tab[i][j] = -1;
                    }
                }
            }
            M925820 m;
            func_0039CCF0(s->p594, D_0093C050[0], &m, s->m4D0);
            func_001FA090(&m, 2.0f, 2.0f, 2.0f);
            func_002AF780(GetEff(), 0x75, &m, 0, 1);
            F3 p0 = ToF3(s->m4D0);
            func_002C5D30(0x432AE, &p0, 0, 0, 0.0f);
            F3 p1 = ToF3(s->m4D0);
            func_002C5D30(0x832AE, &p1, 0, 0, 0.0f);
            s32 h = s->i170C;
            if (h < 0) {
                Snd* snd = GetSnd();
                if (snd && snd->on && snd->p4) func_002C5000(snd->p4, h, -1, -1);
                s->i170C = -1;
            }
            s->i9A8++;
        }
    case 2:
        if (t - s->fA20 < 30.0f) {
            CVector_ENM_DAY a = func_008D0870(CVector_ENM_DAY(2.0f, 0.4f, -25.0f), CVector_ENM_DAY(0.0f, 0.0f, t - s->fA20));
            CVector_ENM_DAY b(0.0f, 0.4f, 0.0f);
            func_00921910(s, a, b, 0, 0, 0.0f, 1.0f);
        } else {
            if (s->i1654 != -1) {
                void* o = D_00872CE8->p6F8;
                if (o) {
                    F8 f;
                    f.a = 30.0f;
                    f.b = 0;
                    func_00298E00(o, s->i1654, f);
                    func_00298C50(o, s->i1654, 0);
                }
                s->i1654 = -1;
            }
            func_00922790(s);
            bool on = 1;
            InvokeTargetByIdWithFileLine(s->m20, D_009449D0, 0x575, func_001ED750(D_00872F48, 0, 0), Message_MsgEnablePlayerPad_ENM_DAY_MakeSharedPtr_ENM_DAY(on));
        }
        break;
    }
}
