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
struct CO_000DCC90_000D2760 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CO_000DCC90_000D2760(u32 a);
    ~CO_000DCC90_000D2760();
};
struct M { char b[0x40]; } __attribute__((aligned(16)));
struct H { char pad[4]; s16 sz; };
struct Self {
    char pad0[0xE8];
    void* unkE8;
    char padEC[0x5C0 - 0xEC];
    s32 unk5C0;
    f32 unk5C4;
    char pad5C8[0x644 - 0x5C8];
    void* unk644;
    void* unk648;
    char pad64C[4];
    char unk650[0x6E0 - 0x650];
    UnkSharedPtr unk6E0;
};
extern "C" void* D_00872F58;
extern "C" char D_007C2DE0[];
extern u32 D_00804FB8[];
extern u32 D_00804FB0[];
extern u32 D_00873000;
extern "C" void func_001FA490(M* m, const char* s);
extern "C" H* func_00552A30(void* h, int sz, int tag);
extern "C" void* hkpSphereShape_Construct(H* o, f32 f);
extern "C" void func_0023AD20(Self* s);
extern "C" void func_000DBC90(void* a, u32 b, M* m, void* d);
extern "C" void* func_0023AD70(Self* s, const CO_000DCC90_000D2760& c, void* p, u32 d, M* m);
extern "C" UnkSharedPtr func_0023AEE0(Self* s, void* p);
extern "C" void func_0023B0A0(Self* s, s32 a);
extern "C" void func_004D87E0(Self* self) {
    if (self->unk648 == 0) {
        M m;
        func_001FA490(&m, D_007C2DE0);
        H* o = func_00552A30(D_00872F58, 0x20, 0x26);
        o->sz = 0x20;
        if (o) {
            o = (H*)hkpSphereShape_Construct(o, self->unk5C4);
        }
        self->unk648 = o;
        func_0023AD20(self);
        func_000DBC90(self->unkE8, D_00804FB8[self->unk5C0], &m, self->unk650);
        self->unk644 = func_0023AD70(self, CO_000DCC90_000D2760(D_00804FB0[0]), self->unk648, D_00873000, &m);
        self->unk6E0 = func_0023AEE0(self, self->unk644);
        func_0023B0A0(self, 1);
    }
}
