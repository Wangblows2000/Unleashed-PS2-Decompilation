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
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
typedef CVector V;
extern "C" void* func_000D6BD0(unsigned int n);
struct CC_GimSonicBreakablePiece {
    u8 pad[0x1A0];
    CC_GimSonicBreakablePiece(void* a, const V& b, void* c, f32 f);
    static void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
struct RC { virtual ~RC(); u16 size; s16 ref; void release() { if (size) { if (--ref == 0) delete this; } } };
struct S { u16 pad0[2]; u16 h4; u8 pad6[0x20 - 6]; u8 a20[0xC0 - 0x20]; u8 mC0[0x1A0 - 0xC0]; s32 x1A0; u8 pad1A4[0x1DC - 0x1A4]; RC* p1DC; };
struct P { s32 n0; u8 pad[0x2C]; u8 m30[4]; };
extern "C" char D_007EF880[];
extern "C" s16 D_007EF870[];
extern "C" UnkSharedPtr func_001CF060(s32* k);
extern "C" void InvokeTargetByIdWithFileLine(void* p, char* s, s32 n, s32 a, UnkSharedPtr sp);
extern "C" void* func_001F7D20(s32 a);
extern "C" V func_001F9D00(void* p);
extern "C" void func_00108F90(S* self);
extern "C" s32 GimSonicRocketWall_BreakOnDamage(S* self, P* p) {
    {
        s32 k = 2;
        UnkSharedPtr sp = func_001CF060(&k);
        InvokeTargetByIdWithFileLine(self->a20, D_007EF880, 0xAD, p->n0, sp);
    }
    void* x = func_001F7D20(D_007EF870[self->x1A0]);
    new CC_GimSonicBreakablePiece(x, func_001F9D00(self->mC0), p->m30, 1.0f);
    func_00108F90(self);
    if (self->p1DC) {
        self->p1DC->release();
        self->p1DC = 0;
    }
    self->h4 |= 1;
    return 1;
}
/* GimSonicRocketWall_BreakOnDamage was func_003998C0 (address 0x003998C0); evidence: analysis/naming/names.csv */
