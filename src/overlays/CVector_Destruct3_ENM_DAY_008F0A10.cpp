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
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
class UnkRef_008F0A10 {
public:
    virtual ~UnkRef_008F0A10();
    u16 h4;
    s16 h6;
};
class UnkDel_008F0A10 {
public:
    virtual ~UnkDel_008F0A10();
};
class UnkVirt_008F0A10 {
public:
    virtual void v0();
    virtual void v1();
};
struct Flag_008F0A10 { u8 pad[4]; u16 h4; };
extern "C" void func_008F3960(void* a, void* b);
struct Y_008F0A10 {
    u32 a;
    void* p;
    ~Y_008F0A10() { if (p) func_008F3960(this, p); }
};
struct X_008F0A10 {
    Y_008F0A10 y;
    u32 pad8[2];
};
struct O_008F0A10 {
    u8 pad0[0x1C];
    void* vt1C;
    u8 pad20[0x48 - 0x20];
    void* vt48;
    u8 pad4C[0x5A0 - 0x4C];
    UnkVirt_008F0A10 m5A0;
    u8 pad5A4[0x6F0 - 0x5A4];
    UnkVirt_008F0A10 m6F0;
    u8 pad6F4[0x840 - 0x6F4];
    UnkVirt_008F0A10 m840;
    u8 pad844[0x990 - 0x844];
    u8 b990;
    u8 pad991[0xA4C - 0x991];
    u8 mA4C[0xA80 - 0xA4C];
    UnkDel_008F0A10* pA80;
    UnkRef_008F0A10* pA84;
    UnkRef_008F0A10* pA88;
    u8 padA8C[0xAB8 - 0xA8C];
    s32 iAB8;
    u8 padABC[0xAD0 - 0xABC];
    CVector_ENM_DAY vAD0;
    CVector_ENM_DAY vAE0;
    CVector_ENM_DAY vAF0;
    CVector_ENM_DAY vB00;
    CVector_ENM_DAY vB10;
    CVector_ENM_DAY vB20;
    CVector_ENM_DAY vB30;
    u8 padB40[0xB90 - 0xB40];
    CVector_ENM_DAY vB90;
    CVector_ENM_DAY vBA0;
    CVector_ENM_DAY vBB0;
    X_008F0A10 mBC0;
    Flag_008F0A10* pBD0;
    Flag_008F0A10* pBD4;
    u8 padBD8[0xBE0 - 0xBD8];
    u8 mBE0[8];
    UnkSharedPtr spBE8;
    u8 mBF0[4];
};
extern "C" u8 D_00863750[];
extern "C" u8 D_00863780[];
extern "C" s32 D_00874034;
extern "C" s8 D_00874030;
extern "C" u8 D_00948770[];
extern "C" void func_008F1740(O_008F0A10* self);
extern "C" void func_008D4320(void* p);
extern "C" void DisplayerBase_Destruct(void* p, s32 f);
extern "C" void func_00388DD0(void* p, s32 f);
extern "C" void func_0029BB80(void* p, s32 f);
extern "C" void EnemyOpt_Destruct(void* p, s32 f);
extern "C" void func_000D6BF0(void* p);
extern "C" O_008F0A10* CVector_Destruct3_ENM_DAY(O_008F0A10* self, s32 flags) {
    if (self) {
        self->vt1C = D_00863750;
        self->vt48 = D_00863780;
        func_008F1740(self);
        if (self->iAB8) self->pBD0->h4 |= 1;
        if (self->pBD4) self->pBD4->h4 |= 1;
        if (self->pA84) {
            UnkRef_008F0A10* p = self->pA84;
            if (p->h4) {
                if (--p->h6 == 0) delete p;
            }
            self->pA84 = 0;
        }
        if (self->pA80) {
            delete self->pA80;
            self->pA80 = 0;
        }
        if (self->pA88) {
            UnkRef_008F0A10* p = self->pA88;
            if (p->h4) {
                if (--p->h6 == 0) delete p;
            }
            self->pA88 = 0;
        }
        self->m5A0.v1();
        self->m6F0.v1();
        self->m840.v1();
        if (self->b990) {
            if (D_00874034 > 0) {
                if (--D_00874034 == 0) {
                    func_008D4320(D_00948770);
                    D_00874030 = 0;
                }
                self->b990 = 0;
            }
        }
        DisplayerBase_Destruct(self->mBF0, -1);
        self->spBE8.UnkSharedPtr::~UnkSharedPtr();
        func_00388DD0(self->mBE0, -1);
        self->mBC0.X_008F0A10::~X_008F0A10();
        self->vBB0.CVector_ENM_DAY::~CVector_ENM_DAY();
        self->vBA0.CVector_ENM_DAY::~CVector_ENM_DAY();
        self->vB90.CVector_ENM_DAY::~CVector_ENM_DAY();
        self->vB30.CVector_ENM_DAY::~CVector_ENM_DAY();
        self->vB20.CVector_ENM_DAY::~CVector_ENM_DAY();
        self->vB10.CVector_ENM_DAY::~CVector_ENM_DAY();
        self->vB00.CVector_ENM_DAY::~CVector_ENM_DAY();
        self->vAF0.CVector_ENM_DAY::~CVector_ENM_DAY();
        self->vAE0.CVector_ENM_DAY::~CVector_ENM_DAY();
        self->vAD0.CVector_ENM_DAY::~CVector_ENM_DAY();
        func_0029BB80(self->mA4C, -1);
        EnemyOpt_Destruct(self, 0);
        if ((s16)flags > 0) func_000D6BF0(self);
    }
    return self;
}
