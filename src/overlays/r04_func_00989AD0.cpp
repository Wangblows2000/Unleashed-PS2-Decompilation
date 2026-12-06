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
struct CO_0098B680_0098C4C0 { u32 unk0, unk4, unk8; CO_0098B680_0098C4C0(u32 a); ~CO_0098B680_0098C4C0(); };
extern u32 D_00999FE0[];
extern const u32 D_00999FC0[];
extern "C" void* func_00164120(void* p);
extern "C" s32 func_0098C200(void* p, u32 a);
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_0098B680_0098C4C0& a, f32 f);
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_000E1670(void* obj);
extern "C" void func_000E16E0(void* obj, s32 flags);
extern "C" void func_000E1830(void* m, s32 a);
extern void* D_00872CC0;
extern s8 D_00874414;
extern u8 D_0099C880[];
extern u8 D_0099C850[];
static inline void* GetMgr() {
    if (!D_00872CC0) {
        if (!D_00874414) {
            func_000E1670(D_0099C880);
            __register_global_object(D_0099C880, (void*)func_000E16E0, D_0099C850);
            D_00874414 = 1;
        }
        D_00872CC0 = D_0099C880;
    }
    return D_00872CC0;
}
extern "C" void func_001FA490(void* d, const void* s);
struct M { u8 b[0x40]; M() {} M& operator=(const M& o) { func_001FA490(this, &o); return *this; } };
class CVector_DRAGOON {
public:
    f32 x, y, z;
    virtual ~CVector_DRAGOON() {}
};
extern "C" CVector_DRAGOON func_001F9D00(const M&);
extern "C" void func_001FA0D0(M*, f32, f32, f32);
extern "C" s32 func_00681890(const char*, const char*);
extern "C" s32 func_0039CCF0(void*, const char*, M*, M*);
extern "C" void func_003D3890(void*, const CVector_DRAGOON&);
extern "C" void func_003D3A20(void*, const CVector_DRAGOON&, s32);
extern "C" char D_0099A368[];
extern "C" char D_0099A2C0[];
struct B9B4 { u8 p[0x37C]; u8 b37C; };
struct S {
    u8 p0[0x4D0]; M m4D0; u8 p510[0x594 - 0x510]; void* p594;
    u8 p598[0x99C - 0x598]; u32 w99C; u8 p9A0[0x9A8 - 0x9A0]; f32 f9A8; u8 p9AC[0x9B4 - 0x9AC]; B9B4* p9B4;
    u8 p9B8[0xBB4 - 0x9B8]; f32 fBB4; f32 fBB8; u8 pBBC[4]; f32 fBC0; f32 fBC4;
    u8 pBC8[0xD54 - 0xBC8]; void* pD54; void* pD58; void* pD5C; void* pD60;
    u8 pD64[0xF10 - 0xD64]; f32 fF10; u8 pF14[0xF28 - 0xF14]; s32 wF28;
    u8 pF2C[0xF94 - 0xF2C]; u8 uF94[4];
};
static inline void play(S* s, const u32& a) {
    if (func_0098C200(func_00164120(s->uF94), D_00999FE0[0])) {
        void* p = func_00164120(s->uF94);
        if (func_0098C200(p, a)) {
            func_001620C0(s->uF94, CO_0098B680_0098C4C0(a), 0.0f);
        }
    }
}
extern "C" s32 func_00989AD0(S* s) {
    func_000E1830(GetMgr(), 0);
    if (s->p9B4->b37C && s->wF28) {
    M m;
    if (!(s->p594 && func_00681890(D_0099A368, D_0099A2C0) && func_0039CCF0(s->p594, D_0099A368, &m, &s->m4D0))) {
        m = s->m4D0;
    }
    func_001FA0D0(&m, 0.0f, 16.0f, 0.0f);
    if (s->w99C < 8) {
        play(s, D_00999FC0[0]);
        if (s->w99C < 4) {
            s->f9A8 = s->fBC0;
            s->fF10 = s->fBB4;
        } else if (s->w99C < 8) {
            s->f9A8 = s->fBC4;
            s->fF10 = s->fBB8;
        }
        func_003D3890(s->pD54, func_001F9D00(m));
        func_003D3A20(s->pD58, func_001F9D00(m), 1);
        s->wF28 = 0;
        return 1;
    } else {
        func_003D3890(s->pD5C, func_001F9D00(m));
        func_003D3A20(s->pD60, func_001F9D00(m), 1);
        s->wF28 = 0;
        return 1;
    }
    }
    return 0;
}
