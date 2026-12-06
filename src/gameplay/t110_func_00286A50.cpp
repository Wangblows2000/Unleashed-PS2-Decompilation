#include "common.h"
inline void* operator new(unsigned int, void* p) { return p; }
extern "C" void CSDLIB_RCPtrAbs_Construct(void*);
extern "C" void func_002865A0(void*, s32);
extern "C" void func_00286560(void*, s32);
extern "C" u8 D_0084A130[];
struct Sub { void* vt; char pad[4]; };
static inline void initSub(Sub& r) {
    CSDLIB_RCPtrAbs_Construct(&r);
    r.vt = D_0084A130;
    func_002865A0(&r, 0);
    func_00286560(&r, 0);
}
class C_00851E90 {
public:
    virtual ~C_00851E90();
    virtual void assign(const C_00851E90* o);
    Sub sub;
    s32 wC;
    C_00851E90() { Sub& r = sub; initSub(r); wC = 0; }
};
class C_00851E80 : public C_00851E90 {
public:
    C_00851E80(const C_00851E90* o) { assign(o); }
};
class C_00851F40 {
public:
    virtual ~C_00851F40();
    virtual void assign(const C_00851F40* o);
    Sub sub;
    s32 wC;
    C_00851F40() { Sub& r = sub; initSub(r); wC = 0; }
};
class C_00851F30 : public C_00851F40 {
public:
    C_00851F30(const C_00851F40* o) { assign(o); }
};
struct S {
    char pad0[4];
    char f4[8];
    s32 wC;
    char pad10[0x84 - 0x10];
    C_00851E90* p84;
    C_00851F40* p88;
    char pad8C[4];
    f32 f90, f94, f98, f9C, fA0;
    char fA4[0xB0 - 0xA4];
    s32 wB0;
    char padB4[0xC4 - 0xB4];
    s32 wC4;
    s32 wC8;
    s32 wCC;
    char padD0[0xF4 - 0xD0];
    char* pF4;
};
extern "C" void CsdmRCPtr_Assign(void*, const void*);
extern "C" void func_00286FD0(S*);
extern "C" void CSDLIB_CScene_vfunc01(S* d, const S* s) {
    CsdmRCPtr_Assign(d->f4, s->f4);
    d->wC = s->wC;
    if (d->p84) {
        d->p84->~C_00851E90();
        d->p84 = 0;
    }
    if (s->p84) d->p84 = new (d->pF4 + 0x20) C_00851E80(s->p84);
    if (d->p88) {
        d->p88->~C_00851F40();
        d->p88 = 0;
    }
    if (s->p88) d->p88 = new (d->pF4) C_00851F30(s->p88);
    func_00286FD0(d);
    CsdmRCPtr_Assign(d->fA4, s->fA4);
    d->f90 = s->f90;
    d->f94 = s->f94;
    d->f98 = s->f98;
    d->f9C = s->f9C;
    d->fA0 = s->fA0;
    d->wCC = s->wCC;
    d->wB0 = s->wB0;
    d->wC4 = s->wC4;
    d->wC8 = s->wC8;
    d->wCC = s->wCC;
}
/* CSDLIB_CScene_vfunc01 was func_00286A50 (address 0x00286A50); evidence: analysis/naming/names.csv */
