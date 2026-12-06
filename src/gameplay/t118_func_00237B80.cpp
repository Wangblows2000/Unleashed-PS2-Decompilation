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
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
    UnkSharedPtr& operator=(const UnkSharedPtr& r) {
        px = r.px;
        pn = r.pn;
        return *this;
    }
};
void* operator new(unsigned int n);
class CC_002B7560 { public: char pad[0x28]; CC_002B7560(); };
struct CO_00237E00_002284C0 { void* px; void* pi; CO_00237E00_002284C0(CC_002B7560* p); ~CO_00237E00_002284C0(); };
struct S { UnkSharedPtr sp0; UnkSharedPtr sp8; UnkSharedPtr sp10; };
extern "C" {
UnkSharedPtr KeyframedPathManager_MakeSharedPtr();
void func_00237DD0(void* a, void* b);
void func_002B7590(CC_002B7560* p, void* a, unsigned long b);
UnkSharedPtr KeyframedPathScene_MakeSharedPtr(void* p, UnkSharedPtr* q);
}
static inline void swp(const CO_00237E00_002284C0& t, void* s) { func_00237DD0((void*)&t, s); }
static inline void reset(void* s, CC_002B7560* p) { swp(CO_00237E00_002284C0(p), s); }
extern "C" void CPathContainer_Init(S* self, void* a, u32 b) {
    self->sp0 = KeyframedPathManager_MakeSharedPtr();
    CC_002B7560* q = new CC_002B7560;
    reset(&self->sp8, q);
    func_002B7590(q, a, b);
    self->sp10 = KeyframedPathScene_MakeSharedPtr(self->sp0.px, &self->sp8);
}
/* CPathContainer_Init was func_00237B80 (address 0x00237B80); evidence: analysis/naming/names.csv */
