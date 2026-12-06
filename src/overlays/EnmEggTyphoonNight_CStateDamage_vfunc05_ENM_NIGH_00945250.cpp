/* t73: ENM_NIGH 0x00945250, 1592 bytes. Per-frame state machine of a night enemy action; plays named
 * reactions through a shared-pointer returning helper. Motion ids and field roles TENTATIVE. */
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
struct CO_008D6760_008D7720 { u32 unk0, unk4, unk8; CO_008D6760_008D7720(const void* a); ~CO_008D6760_008D7720(); };
struct P594_00945250 { char pad0[0x110]; f32 f110; };
struct Owner_00945250 {
    char pad0[0x4D0];
    char a4D0[0x40];
    char pad510[0x594 - 0x510];
    P594_00945250* p594;
    char pad598[0xA20 - 0x598];
    char aA20[0x70];
    CVector_ENM_NIGH vA90;
    char padAA0[0xAD0 - 0xAA0];
    s32 iAD0;
    char padAD4[0xAF4 - 0xAD4];
    s32 iAF4;
    char padAF8[0xB30 - 0xAF8];
    CVector_ENM_NIGH vB30;
    char padB40[0xC34 - 0xB40];
    s32 iC34;
    char padC38[0xC44 - 0xC38];
    s32 iC44;
    f32 fC48;
};
struct T_00945250 {
    char pad0[0x5C];
    f32 f5C;
    s32 state;
    s32 i64;
};
extern "C" {
extern f32 D_0087006C;
extern const char* D_0097EFB0[];
extern const char* D_0097F010[];
extern const char* D_0097EF78[];
Owner_00945250* func_00164070();
f32* func_00164090(T_00945250* s);
CVector_ENM_NIGH func_001F9C80(const void* m);
f32 func_001F96E0(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
f32 func_0039C0D0(P594_00945250* p);
void func_0039C070(P594_00945250* p, f32 f);
s32 func_00278A50(Owner_00945250* o);
s32 func_00941760(Owner_00945250* o);
s32 func_009416A0(Owner_00945250* o);
void func_009431F0(Owner_00945250* o, s32 a, s32 b, s32 c, s32 d, f32 f);
void func_00943280(Owner_00945250* o, s32 id, s32 f, s32 h);
UnkSharedPtr func_001620C0(void* p, const CO_008D6760_008D7720& a, f32 f);
}
inline bool Far_00945250(Owner_00945250* o) { f32 r = func_0039C0D0(o->p594); return o->p594->f110 > r - 10.0f; }
extern "C" void EnmEggTyphoonNight_CStateDamage_vfunc05_ENM_NIGH(T_00945250* s) {
    Owner_00945250* o = func_00164070();
    f32 dt = D_0087006C * *func_00164090(s);
    if (o->iAD0) {
        o->vA90.x *= 0.9f;
        o->vA90.z *= 0.9f;
    }
    s32 st = s->state;
    if (st == 0) {
        switch (o->iAF4) {
        case 0:
            if (Far_00945250(o)) s->state = 100;
            break;
        case 1:
            if (s->i64 <= 0) {
                if (func_00278A50(o) && func_00941760(o)) s->i64++;
            }
            if (o->iAD0) {
                f32 d = func_001F96E0(o->vB30, func_001F9C80(o->a4D0));
                if (d > 0.0f) {
                    func_009431F0(o, 4, 0, 1, 0, 0.2f);
                } else {
                    func_009431F0(o, 5, 0, 1, 0, 0.2f);
                }
                func_0039C070(o->p594, 15.0f);
                s->state = 1;
            }
            break;
        case 2:
            if (func_009416A0(o) && o->iAD0) {
                func_009431F0(o, 8, 0, 1, 0, 0.2f);
                func_00943280(o, 0x73EAE, 0, -1);
                s->state = 10;
            }
            break;
        case 3:
            if (Far_00945250(o)) {
                func_001620C0(o->aA20, CO_008D6760_008D7720(D_0097EFB0[0]), 0.0f);
                return;
            }
            break;
        case 4:
        default:
            s->state = 10;
            break;
        }
    } else if (st == 1) {
        if (func_009416A0(o)) {
            f32 d = func_001F96E0(o->vB30, func_001F9C80(o->a4D0));
            if (d > 0.0f) {
                func_009431F0(o, 7, 1, 0, 0, 0.2f);
            } else {
                func_009431F0(o, 6, 1, 0, 0, 0.2f);
            }
            s->state = 2;
            return;
        }
    } else if (st == 2) {
        s->f5C += dt;
        if (s->f5C > 1.0f) {
            if (func_00278A50(o)) {
                f32 d = func_001F96E0(o->vB30, func_001F9C80(o->a4D0));
                if (d > 0.0f) {
                    func_009431F0(o, 0x13, 0, 0, 0, 0.2f);
                } else {
                    func_009431F0(o, 0x12, 0, 0, 0, 0.2f);
                }
                o->iC34 = 0;
                s->state = 3;
                return;
            }
            func_001620C0(o->aA20, CO_008D6760_008D7720(D_0097F010[0]), 0.0f);
            return;
        }
    } else if (st == 3) {
        if (func_009416A0(o)) s->state = 100;
    } else if (st == 10) {
        if (func_009416A0(o)) {
            func_009431F0(o, 6, 1, 1, 0, 1.0f);
            s->state = 11;
        }
    } else if (st == 11) {
        if (o->iAD0) {
            func_009431F0(o, 0x12, 0, 1, 0, 1.0f);
            o->iC34 = 0;
            s->state = 3;
        }
    } else if (st == 12) {
        if (o->iAD0) {
            func_009431F0(o, 0x12, 0, 1, 0, 1.0f);
            o->iC34 = 0;
            s->state = 3;
        }
    } else if (st == 100) {
        func_001620C0(o->aA20, CO_008D6760_008D7720(D_0097EF78[0]), 0.0f);
        return;
    }
    if (o->iC44 && !o->iAD0) o->fC48 = 30.0f;
}
