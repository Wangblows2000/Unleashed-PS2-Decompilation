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
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
struct R4D0930 { int a; int b; int c; };
struct Ret4D0930 { int v; Ret4D0930() {} };
extern "C" void func_00109CA0(R4D0930*);
extern "C" void* func_00109540(void*, int);
extern "C" void func_001FE260(void* p, void* s);
extern "C" void func_001FD0F0(void*, R4D0930*, int);
extern "C" void func_00109B10(Ret4D0930*, R4D0930*, int*, int**);
extern "C" const C_0084A2C0 D_007C2DD0;
extern "C" char D_008045B0[];
extern "C" int func_0010BB70(void* p);
extern "C" UnkSharedPtr func_00328620(const u32& k, const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" void func_0010BD30(void* p, const void* s, int n, int a, f32 f, UnkSharedPtr sp);
struct S4D0930 { char pad[0x20]; char a20[0xA0]; char aC0[0x120]; u8 b1E0; char pad2[0x260 - 0x1E1]; u32 n260; };
inline bool isDone(S4D0930* s) { return s->b1E0 == 2; }
extern "C" void func_004D0930(S4D0930* self) {
    u32 k;
    s32 d = self->b1E0 == 2;
    if (d) return;
    void* m = func_00109540(self, 1);
    R4D0930 r;
    func_00109CA0(&r);
    func_001FE260(m, self->aC0);
    func_001FD0F0(m, &r, 0);
    if (!r.a) {
        Ret4D0930 ret;
        int v;
        int* p;
        p = &r.b;
        v = r.c;
        func_00109B10(&ret, &r, &v, &p);
        return;
    }
    {
        Ret4D0930 ret;
        int v;
        int* p;
        p = &r.b;
        v = r.c;
        func_00109B10(&ret, &r, &v, &p);
    }
    k = self->n260;
    func_0010BD30(self->a20, D_008045B0, 0x3A9, func_0010BB70(self->a20), 0.0f, UnkSharedPtr((const UnkSharedPtr&)func_00328620(k, C_0084A2C0(D_007C2DD0), C_0084A2C0(D_007C2DD0))));
}
