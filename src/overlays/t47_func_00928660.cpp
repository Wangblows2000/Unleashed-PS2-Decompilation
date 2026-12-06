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
struct T47Obj00928660 { u32 unk0; };
struct T47Sp00928660 { T47Obj00928660* px; UnkSharedCount pn; };
struct T47SpB00928660 {
    void* px;
    UnkSharedCount pn;
    T47SpB00928660(const T47Sp00928660& r) : px(r.px), pn(r.pn) {}
};
struct O00928660 {
    u8 pad0[0x20];
    u8 v20[0x9A0 - 0x20];
    s32 i9A0;
    u8 pad9A4[0x9AC - 0x9A4];
    s32 i9AC;
    void* p9B0;
};
class UnkVirt_00928660 {
public:
    char pad[0x1C];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual s32 v40(s32 a);
};
extern "C" u8 D_00944EC0[];
extern "C" s32 func_00278A50(void* o);
extern "C" void func_00278870(void* o, f32 f);
extern "C" T47Sp00928660 func_008D2790(const s32& n);
extern "C" T47Sp00928660 func_008FF910(const void* p);
extern "C" void InvokeTargetByIdWithFileLine(void* p, const void* a, u32 b, void* c, T47SpB00928660 sp);
extern "C" void func_0090E700(void* o);
extern "C" s32 func_00928660(O00928660* self, u8* p) {
    if (!self->i9A0) return 0;
    if (!func_00278A50(self)) return 0;
    if (self->i9AC) return 0;
    if (!((UnkVirt_00928660*)self)->v40(*(s32*)(p + 0x10))) return 0;
    func_00278870(self, 1.0f);
    s32 n = 1;
    InvokeTargetByIdWithFileLine(self->v20, D_00944EC0, 0x13F, *(void**)p, func_008D2790(n));
    InvokeTargetByIdWithFileLine(self->v20, D_00944EC0, 0x142, self->p9B0, func_008FF910(p + 0x30));
    func_0090E700(self);
    return 1;
}
