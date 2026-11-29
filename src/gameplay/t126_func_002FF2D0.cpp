#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class UnkVirt_002FF2D0 {
public:
    long use_count_;
    long weak_count_;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() { if (--weak_count_ == 0) destroy(); }
};
struct SC {
    UnkVirt_002FF2D0* pi_;
    SC() : pi_(0) {}
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct E { char name[0x38]; u32 n38; u32 n3C; E() : n38(0), n3C(0) { name[0] = 0; } };
struct F { u32 n0; f32 f4; f32 f8; f32 fC; f32 f10; };
struct SPE { E* px; SC pn; SPE() : px(0) {} E* operator->() const { return px; } };
struct SPF { F* px; SC pn; SPF() : px(0) {} F* operator->() const { return px; } };
struct CO_002FF820_002FF740 { E* px; void* pn; CO_002FF820_002FF740(E* p); ~CO_002FF820_002FF740(); };
struct CO_002FF680_002FF5A0 { F* px; void* pn; CO_002FF680_002FF5A0(F* p); ~CO_002FF680_002FF5A0(); };
struct VecE { u32 cap; u32 size; SPE* data; };
struct VecF { u32 cap; u32 size; SPF* data; };
struct S { char p0[4]; u8 b4; char p5[3]; VecE v8; VecF v14; u32 n20; };
extern "C" u32 func_002FCD20(char** p);
extern "C" f32 func_002FCD70(char** p);
extern "C" void func_00681F90(char* d, char* s, u32 n);
extern "C" void func_002FF7F0(CO_002FF820_002FF740* t, SPE* o);
extern "C" void func_002FF650(CO_002FF680_002FF5A0* t, SPF* o);
extern "C" void func_002FF9E0(VecE* v, SPE* pos, int n, SPE* val);
extern "C" void func_002FFEE0(VecF* v, SPF* pos, int n, SPF* val);
static inline void resetE(SPE& e, E* p) { CO_002FF820_002FF740 t(p); func_002FF7F0(&t, &e); }
static inline void resetF(SPF& f, F* p) { CO_002FF680_002FF5A0 t(p); func_002FF650(&t, &f); }
extern "C" void func_002FF2D0(S* s, char* data) {
    char* p = data;
    p += func_002FCD20(&p);
    s->n20 = func_002FCD20(&p);
    for (u32 i = 0; i < s->n20; i++) {
        SPE e;
        resetE(e, new E);
        u32 len = func_002FCD20(&p);
        func_00681F90(e->name, p, len);
        e->name[len] = 0;
        p += len;
        if (len & 3) {
            for (u32 j = 0; j < 4 - (len & 3); j++) p++;
        }
        e->n38 = func_002FCD20(&p);
        e->n3C = func_002FCD20(&p);
        func_002FF9E0(&s->v8, s->v8.data + s->v8.size, 1, &e);
    }
    u32 cnt = func_002FCD20(&p);
    for (u32 i = 0; i < cnt; i++) {
        SPF f;
        resetF(f, new F);
        f->n0 = func_002FCD20(&p);
        f->f4 = func_002FCD70(&p);
        f->f8 = func_002FCD70(&p);
        f->fC = func_002FCD70(&p);
        f->f10 = func_002FCD70(&p);
        func_002FFEE0(&s->v14, s->v14.data + s->v14.size, 1, &f);
    }
    s->b4 = 1;
}
