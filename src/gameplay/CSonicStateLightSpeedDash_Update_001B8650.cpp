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
struct CVector {
    f32 x, y, z;
    virtual ~CVector() {}
};
class G { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); char pad[0x110]; void* m114; };
extern "C" u32 D_00870F5C;
extern "C" f32 D_00872EE0;
extern "C" G* func_00164070(void* s);
extern "C" s32 func_001E2410(G* g);
extern "C" f32 func_0017F480(G* g);
extern "C" s32 func_00167510(void* a, s32* b, f32* c, s32 d);
extern "C" f32 func_00167660(s32 a);
extern "C" UnkSharedPtr func_00163F10(void* p, const CO_000DCC90_000D2760& a, f32 f);
extern "C" CVector func_00183450(G* g);
extern "C" CVector func_0016DE60(G* g);
extern "C" CVector func_000ED2F0(const CVector& a, const CVector& b);
extern "C" f32 func_001F93A0(const CVector& a);
static inline void fire(char* self, G* g) {
    func_00163F10(self, CO_000DCC90_000D2760(D_00870F5C), 0.0f);
    g->v48();
}
extern "C" void CSonicStateLightSpeedDash_Update(char* self) {
    G* g = func_00164070(self);
    if (!func_001E2410(g)) {
        f32 v = *(f32*)(self + 0x68) + func_0017F480(g);
        *(f32*)(self + 0x68) = v;
        if (v > 0.1f) {
            fire(self, g);
            return;
        }
    } else {
        *(f32*)(self + 0x68) = 0.0f;
    }
    {
        s32 a;
        f32 b;
        f32 f;
        if (func_00167510(g->m114, &a, &b, 0xF5)) {
            f = b * func_00167660(a);
        } else {
            f = D_00872EE0;
        }
        f = f / 2.0f * func_0017F480(g);
        bool c = func_001F93A0(func_000ED2F0(func_00183450(g), func_0016DE60(g))) < f;
        if (c) {
            fire(self, g);
        }
    }
}
/* CSonicStateLightSpeedDash_Update was func_001B8650 (address 0x001B8650); evidence: analysis/naming/names.csv */
