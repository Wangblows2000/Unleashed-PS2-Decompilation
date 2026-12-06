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
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr& operator=(const UnkSharedPtr& r) {
        px = r.px;
        pn = r.pn;
        return *this;
    }
};
extern "C" void* func_000D6BD0(unsigned int);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_00201EC0 { public: char pad[8]; CC_00201EC0(void* a, void* b, void* c, void* d, s32 e); };
struct X { char b[8]; X(const X&); };
struct S { char pad[4]; UnkSharedPtr sp; char pC[0x60 - 0xC]; char m60[0x10]; char m70[0x10]; s32 n80; };
extern "C" void* D_00872F48;
extern "C" UnkSharedPtr CConvexShape_MakeSharedPtr();
extern "C" void* func_001ECFA0(void* p);
extern "C" void* func_0023A590(void* p);
extern "C" X func_002AE8D0(CC_00201EC0* o);
extern "C" void func_0017F770(X* x, void* p);
extern "C" void func_0017E2C0(X* x, s32 f);
extern "C" void func_002AE970(S* s) {
    {
        UnkSharedPtr t = CConvexShape_MakeSharedPtr();
        s->sp = t;
    }
    CC_00201EC0* o = new CC_00201EC0(func_001ECFA0(D_00872F48), func_0023A590(s->sp.px), s->m60, s->m70, s->n80);
    X x = func_002AE8D0(o);
    func_0017F770(&x, (char*)s + 0xC);
    func_0017E2C0(&x, -1);
}
