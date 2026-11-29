#include "common.h"
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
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
    UnkSharedCount(const UnkSharedCount& r);
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
    ~UnkSharedPtr() {}
};
struct Ctx { char pad[0x10]; f32* f10; s32 f14; s32 f18; s32 f1C; };
extern "C" {
void* func_001C57E0(void* p);
UnkSharedPtr func_001DC820(void* e);
s32 func_00182E50(void* e);
UnkSharedPtr func_00184820(void* e);
UnkSharedPtr func_001847F0(void* e);
void func_002383A0(void* p, s32 a, s32 b, s32 c);
f32 func_00238420(void* p);
}
extern "C" s32 func_001C51F0(void* self, Ctx* c) {
    void* e = func_001C57E0(self);
    void* a;
    void* b;
    a = b = func_001DC820(e).px;
    if (!b) {
        if (!func_00182E50(e)) {
            a = func_00184820(e).px;
            b = func_00184820(e).px;
        } else {
            a = func_001847F0(e).px;
            b = func_00184820(e).px;
        }
    }
    if (!a) return 0;
    func_002383A0(a, c->f14, c->f18, c->f1C);
    *c->f10 = func_00238420(b);
    return 1;
}
