#include "common.h"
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
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr& operator=(const UnkSharedPtr& r) {
        px = r.px;
        pn = r.pn;
        return *this;
    }
};
enum EE { EA, EB };
struct E { s32 w0; char pad[0x3C]; };
struct P {
    E* arr;
    u32 n;
    u8 b8;
    E& operator[](u32 i) { return *(arr + i); }
    u32 size() { return n; }
};
struct PtrP { P* px; UnkSharedCount pn; char pad[8]; };
struct Self {
    char pad0[4];
    void* arr;
    EE w8;
    u32 wC;
    f32 f10;
    UnkSharedPtr sp;
    char pad1c[4];
    char m20[1];
};
extern "C" PtrP func_00227630(void* p, s32 k);
extern "C" void* func_000D6BE0(u32 n);
extern "C" void func_000D6C10(void* p);
extern "C" f32 func_00226930(void* buf, u32 n, P* p, void* m, s32 k, s32 z);
extern "C" void func_001FA490(void* d, void* s);
inline s32 g(s32 a, s32 b, s32 k) {
    if (a == 1 && b == 1) return 1;
    return k;
}
inline P* getp(UnkSharedPtr* r) { return func_00227630(r->px, 0).px; }
extern "C" s32 func_00227E20(Self* self, UnkSharedPtr* r, void* m, s32 k, s32 z) {
    P* p = getp(r);
    u32 cnt = 0;
    u32 n = p->size();
    if (n != 0) {
        s32 prev = p->arr->w0;
        for (u32 i = 1; i < n; i++) {
            s32 cur = (*p)[i].w0;
            cnt += g(prev, cur, k);
            prev = cur;
        }
        cnt++;
    }
    if (cnt != 0) {
        void* buf = func_000D6BE0(cnt * 44);
        void* old = self->arr;
        self->arr = buf;
        func_000D6C10(old);
        self->wC = cnt;
        self->f10 = func_00226930(buf, cnt, p, m, k, z);
        self->sp = *r;
        self->w8 = p->b8 ? EA : EB;
    }
    func_001FA490(self->m20, m);
    return 1;
}
