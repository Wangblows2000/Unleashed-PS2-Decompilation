#include "common.h"
extern "C" {
void func_000DCC90(void* a, void* b);
void func_000D2760(void* a, s32 b);
}
struct Str {
    u32 w[3];
    Str(void* c) { func_000DCC90(this, c); }
    ~Str() { func_000D2760(this, -1); }
};
class boost_detail_sp_counted_base {
public:
    long use_count_;
    long weak_count_;
    virtual ~boost_detail_sp_counted_base() {}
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
    boost_detail_sp_counted_base* pi_;
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
};
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
struct P { char pad[0x114]; void* o114; };
struct S { char pad[0x6C]; s32 f6c; };
extern "C" P* func_00164070(void* s);
extern "C" s32 func_00182E50(void* p);
extern "C" UnkSharedPtr func_00163F10(void* s, const Str& n, f32 f);
extern "C" CVector func_00183250(void* p);
extern "C" CVector func_0016F6D0(const CVector& v, f32 k);
extern "C" void func_001832D0(void* p, const CVector& v);
extern "C" s32 func_00167510(void* o, void** a, f32* b, s32 id);
extern "C" f32 func_00167660(void* a);
extern "C" f32 func_00164080(void* s);
extern "C" void* D_00870FA8;
extern "C" void* D_00870FA4;
extern "C" f32 D_00872EF4;
static inline void act(P* p) { func_001832D0(p, func_0016F6D0(func_00183250(p), 0.3f)); }
extern "C" void CSonicStateHomingAttack_vfunc05(S* s) {
    void* a;
    f32 b;
    P* p = func_00164070(s);
    if (func_00182E50(p) == 0) goto other;
    func_00163F10(s, Str(D_00870FA8), 0.0f);
    if (s->f6c == 0) act(p);
    return;
other:
    if (s->f6c != 0) goto late;
    f32 lim;
    if (func_00167510(p->o114, &a, &b, 0xD6)) lim = b * func_00167660(a);
    else lim = D_00872EF4;
    if (func_00164080(s) > lim) {
        func_00163F10(s, Str(D_00870FA4), 0.0f);
        act(p);
    }
    goto end;
late:
    if (func_00164080(s) > 1.0f) {
        func_00163F10(s, Str(D_00870FA4), 0.0f);
        act(p);
    }
end:
    ;
}
/* CSonicStateHomingAttack_vfunc05 was func_001BB6D0 (address 0x001BB6D0); evidence: analysis/naming/names.csv */
