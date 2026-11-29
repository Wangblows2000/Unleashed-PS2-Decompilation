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
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) ++pi_->use_count_;
    }
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
};
class UnkVirt_0018EAC0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); virtual void v49();
    virtual void v50();
    virtual UnkSharedPtr v51(s32 a);
    virtual s32 v52();
};
class S : public UnkVirt_0018EAC0 { public: char p0[0x114 - 4]; void* m114; char p1[0x37C - 0x118]; void* m37C; char p2[0x3F4 - 0x380]; s32 m3F4; };
extern "C" {
extern f32 D_00872E4C;
s32 func_001788D0(void* a, s32 b);
f32 func_001F93A0(void* a);
s32 func_00167510(void* a, void** p, f32* f, s32 id);
f32 func_00167660(void* p);
s32 func_0018ED70(S* s, s32 a);
s32 func_0018ED50(S* s, s32 a);
void func_0016EB80(S* s, const UnkSharedPtr& p, s32 f);
}
inline void Set(S* self, s32 n) {
    if (!func_001788D0(self->m37C, 0x43) && self->v52()) {
        {
            UnkSharedPtr p = self->v51(n);
            func_0016EB80(self, p, 1);
        }
        self->m3F4 = n;
    }
}
extern "C" void func_0018EAC0(S* self, void* a) {
    if (func_001788D0(self->m37C, 0x43)) return;
    if (!self->v52()) return;
    f32 t = func_001F93A0(a);
    f32 x, y;
    void* p; f32 k;
    if (func_00167510(self->m114, &p, &k, 0x6B)) x = k * func_00167660(p);
    else x = D_00872E4C;
    void* p2; f32 k2;
    if (func_00167510(self->m114, &p2, &k2, 0x6C)) y = k2 * func_00167660(p2);
    else y = D_00872E4C;
    if (x > 0.0f && x > t) {
        Set(self, func_0018ED70(self, self->m3F4));
    } else if (y > 0.0f && y < t) {
        Set(self, func_0018ED50(self, self->m3F4));
    }
}
