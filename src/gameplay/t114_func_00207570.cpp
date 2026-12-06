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
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr() : px(0), pn() {}
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
};
class CVector {
public:
    f32 x, y, z;
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector() {}
};
struct Q { f32 v[4]; };
struct X { char pad[0x10]; s32 w10; char pad14[0x1C]; f32 f30; };
extern "C" {
extern char D_007C40B0[];
void* func_00164070(void*);
void* func_00189FC0(void*);
s32 func_0027DA80(void*);
UnkSharedPtr Message_MsgGetReactionPlateInfo_MakeSharedPtr();
void func_0016E8B0(void*, char*, s32, s32, UnkSharedPtr);
void func_0027D8B0(void*, s32, f32);
void func_0016DE50(void*, s32);
CVector func_000DB420(void*, void*);
void func_001835F0(void*, void*);
Q func_001F8E60(const CVector&, void*, const CVector&);
void func_00184130(void*, const Q&);
}
inline void upd(char* self, void* c) { func_000DB420(self + 0x70, c); }
inline Q mk(void* c) { return func_001F8E60(CVector(0.0f, 1.0f, 0.0f), c, CVector(0.0f, 0.0f, 1.0f)); }
extern "C" void func_00207570(char* self, s32 a, s32 b, void* c, s32 d, s32 e) {
    void* q;
    void* o = func_00164070(self);
    q = func_00189FC0(o);
    if (func_0027DA80(q) == 0) {
        UnkSharedPtr sp = Message_MsgGetReactionPlateInfo_MakeSharedPtr();
        func_0016E8B0(o, D_007C40B0, 0x99, a, sp);
        X* x = (X*)sp.px;
        func_0027D8B0(q, x->w10, x->f30);
    }
    func_0016DE50(o, b);
    upd(self, c);
    func_001835F0(o, c);
    func_00184130(o, mk(c));
    *(s32*)(self + 0x68) = d;
    *(s32*)(self + 0x6C) = e;
}
