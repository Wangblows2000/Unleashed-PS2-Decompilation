/* t73: ENM_NIGH 0x009474F0, 1508 bytes. Per-frame state machine of a night enemy action (turn to the
 * player, attack, recover); motion ids and field roles TENTATIVE. */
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
extern "C" void func_001F9760(void* d, const void* s);
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
struct CC_001FA490 {
    u32 m[16];
    CC_001FA490(const void* src);
    CC_001FA490() {}
};
struct CO_008D6760_008D7720 { u32 unk0, unk4, unk8; CO_008D6760_008D7720(const void* a); ~CO_008D6760_008D7720(); };
class Owner_009474F0 {
public:
    char pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
    char pad20[0x520 - 0x20];
    CVector_ENM_NIGH v520;
    char a530[0x10];
    char pad540[0x594 - 0x540];
    void* p594;
    char pad598[0xA20 - 0x598];
    char aA20[0x70];
    char aA90[0x40];
    s32 iAD0;
    char padAD4[0xC30 - 0xAD4];
    s32 iC30;
    s32 iC34;
    s32 iC38;
    s32 iC3C;
    s32 iC40;
};
struct T_009474F0 {
    char pad0[0x5C];
    f32 f5C;
    char pad60[0x4];
    s32 state;
};
extern "C" {
extern f32 D_0087006C;
extern f32 D_008705D8;
extern char* D_00872F48;
extern const char* D_0097F010[];
extern const char* D_0097EF78[];
extern char D_0097F070[];
Owner_009474F0* func_00164070();
f32* func_00164090(T_009474F0* s);
CVector_ENM_NIGH func_008D2A00(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
void func_009427E0(Owner_009474F0* o, const CVector_ENM_NIGH& v);
void func_00278B40(Owner_009474F0* o, const CVector_ENM_NIGH& v);
void func_009431F0(Owner_009474F0* o, s32 a, s32 b, s32 c, s32 d, f32 f);
void func_00943280(Owner_009474F0* o, s32 id, s32 f, s32 h);
s32 func_009416A0(Owner_009474F0* o);
s32 func_00278A50(Owner_009474F0* o);
s32 func_00941760(Owner_009474F0* o);
CC_001FA490 func_001F8A30(const void* q);
CVector_ENM_NIGH func_001F9C80(const CC_001FA490& m);
CVector_ENM_NIGH func_008D29C0(const CVector_ENM_NIGH& v);
CVector_ENM_NIGH func_001F9D00(const CC_001FA490& m);
s32 func_0039CCF0(void* o, const char* n, CC_001FA490* out, CC_001FA490* m);
void func_0034EF60(Owner_009474F0* o, const CVector_ENM_NIGH& v, void* b, s32 c, s32 d, f32 f);
UnkSharedPtr func_001620C0(void* p, const CO_008D6760_008D7720& a, f32 f);
}
extern "C" void EnmEggTyphoonNight_CStateReleased_vfunc05_ENM_NIGH(T_009474F0* s) {
    s32 flag;
    Owner_009474F0* o = func_00164070();
    flag = 0;
    s->f5C += D_0087006C * *func_00164090(s);
    switch (s->state) {
    case 0: {
        CVector_ENM_NIGH a(o->v520);
        CVector_ENM_NIGH b(*(CVector_ENM_NIGH*)(D_00872F48 + 0xD0));
        o->iC30 = 0;
        func_009427E0(o, func_008D2A00(b, a));
        func_00278B40(o, a);
        func_009431F0(o, 9, 1, 1, 0, 0.2f);
        s->state = 10;
        break;
    }
    case 1: {
        CVector_ENM_NIGH a(o->v520);
        CVector_ENM_NIGH b(*(CVector_ENM_NIGH*)(D_00872F48 + 0xD0));
        func_009427E0(o, func_008D2A00(a, b));
        o->iC30 = 0;
        func_009431F0(o, 4, 0, 0, 0, 0.2f);
        func_00943280(o, 0x93EAE, 0, -1);
        s->state = 2;
        break;
    }
    case 2:
        if (func_009416A0(o)) {
            if (func_00278A50(o)) {
                func_009431F0(o, 0x13, 0, 0, 0, 0.2f);
                o->iC34 = 0;
                s->state = 11;
            } else {
                o->iC3C = 1;
                func_009431F0(o, 7, 1, 0, 0, 0.2f);
                s->state = 12;
            }
        }
        break;
    case 3:
        if (o->iAD0) {
            CVector_ENM_NIGH a(o->v520);
            CVector_ENM_NIGH b(*(CVector_ENM_NIGH*)(D_00872F48 + 0xD0));
            func_009427E0(o, func_008D29C0(func_001F9C80(func_001F8A30(o->a530))));
            func_009431F0(o, 4, 0, 1, 0, 1.0f);
            func_00943280(o, 0x93EAE, 0, -1);
            s->state = 4;
        }
        break;
    case 4:
        if (func_009416A0(o)) {
            func_009427E0(o, func_001F9C80(func_001F8A30(o->a530)));
            if (func_00278A50(o)) {
                func_009431F0(o, 0x13, 0, 0, 0, 0.2f);
                o->iC34 = 0;
                s->state = 11;
            } else {
                o->iC3C = 1;
                func_009431F0(o, 7, 1, 0, 0, 0.2f);
                s->state = 12;
            }
        }
        break;
    case 10:
        flag = 1;
        break;
    case 11:
        if (func_009416A0(o)) flag = 1;
        break;
    case 12:
        if (func_009416A0(o)) {
            func_001620C0(o->aA20, CO_008D6760_008D7720(D_0097F010[0]), 0.0f);
            return;
        }
        break;
    }
    if (o->iC38) {
        if (o->iAD0) o->iC38 = 0;
        CC_001FA490 x;
        CC_001FA490 m(o->v24());
        if (func_0039CCF0(o->p594, D_0097F070, &x, &m)) {
            func_0034EF60(o, func_001F9D00(x), o->aA90, -1, -1, 1.5f);
        }
    }
    if (s->f5C > D_008705D8 && o->iC40) func_00941760(o);
    if (flag) {
        func_001620C0(o->aA20, CO_008D6760_008D7720(D_0097EF78[0]), 0.0f);
    }
}
