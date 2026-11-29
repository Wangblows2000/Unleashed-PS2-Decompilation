#include "common.h"
struct Cnt {
    long use_count_;
    long weak_count_;
    virtual ~Cnt();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            if (--weak_count_ == 0) destroy();
        }
    }
};
struct SC {
    Cnt* pi_;
    SC(const SC& r) : pi_(r.pi_) { if (pi_ != 0) ++pi_->use_count_; }
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SP {
    void* px;
    SC pn;
};
struct V3 { f32 x, y, z; };
struct Tb { const char* name; s32 v; };
struct COB { void* a; u32 b; void* c; };
class CO_000DCC90_000D2760 : public COB { public: CO_000DCC90_000D2760(const char* s); ~CO_000DCC90_000D2760(); };
class CO_000F98C0_000D2760 : public COB { public: CO_000F98C0_000D2760(void* s); ~CO_000F98C0_000D2760(); };
struct Obj { char p0[0x10]; SP sp; s32 m18; char m1C[0xC]; f32 m28; };
extern "C" {
extern V3* D_00754B70[];
extern V3* D_008A4618[];
extern Tb D_00754A10[];
s32 func_0053A0B0(V3* v);
SP func_00162200(void* a, SP p, f32 f);
SP func_001620C0(void* a, const COB& o, f32 f);
}
static inline void Play(void* a, const COB& o, f32 f) { func_001620C0(a, o, f); }
extern "C" void func_000F45B0(char* self, Obj* p) {
    if (!*(void**)(self + 0x344)) return;
    V3 v = *(p->sp.px == 0 ? D_008A4618[0] : D_00754B70[0]);
    if (func_0053A0B0(&v)) {
        func_00162200(self + 0x4C, p->sp, p->m28);
    } else {
        s32 k = p->m18;
        if (k != -1) {
            func_001620C0(self + 0x4C, CO_000DCC90_000D2760(D_00754A10[k].name), p->m28);
        } else {
            func_001620C0(self + 0x4C, CO_000F98C0_000D2760(p->m1C), p->m28);
        }
    }
}
