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
extern "C" void func_001F9760(void* d, const void* s);
class CVector { public: f32 x, y, z; CVector(const CVector& o) { func_001F9760(this, &o); } virtual ~CVector() {} };
class UnkVirt_001E6690 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual f32 v6(const CVector* a, f32 k);
    virtual void v7(); virtual void v8();
    virtual void v9(f32 k);
};
struct P { char pad[0x10]; UnkSharedPtr m10; };
extern "C" {
extern char D_007BDD00[];
bool func_001D7D80(void* self, s32* key, CVector v, f32 f);
UnkSharedPtr Message_MsgGetForwardPathController_MakeSharedPtr();
bool InvokeTargetByIdWithFileLine(void* a, char* s, int n, s32 v, UnkSharedPtr p);
}
extern "C" bool CSonicContext_GetForwardPathController(char* self, const CVector* a, UnkSharedPtr* out, s32* key, f32 f) {
    if (func_001D7D80(self, key, *a, f)) {
        UnkSharedPtr p = Message_MsgGetForwardPathController_MakeSharedPtr();
        if (InvokeTargetByIdWithFileLine(*(char**)(self + 0xD0) + 0x20, D_007BDD00, 0x2294, *key, p)) {
            *out = ((P*)p.px)->m10;
            UnkVirt_001E6690* o = (UnkVirt_001E6690*)out->px;
            o->v9(o->v6(a, 1.0f));
            return true;
        }
    }
    return false;
}
/* CSonicContext_GetForwardPathController was func_001E6690 (address 0x001E6690); evidence: analysis/naming/names.csv */
