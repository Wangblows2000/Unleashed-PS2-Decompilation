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
class CSDLIB_CResourceBase_CSDLIB_Motion {
public:
    virtual ~CSDLIB_CResourceBase_CSDLIB_Motion();
    virtual void assign(const CSDLIB_CResourceBase_CSDLIB_Motion* o);
    Sub sub;
    s32 wC;
    CSDLIB_CResourceBase_CSDLIB_Motion() { Sub& r = sub; initSub(r); wC = 0; }
};
class CSDLIB_CMotion : public CSDLIB_CResourceBase_CSDLIB_Motion {
public:
    CSDLIB_CMotion(const CSDLIB_CResourceBase_CSDLIB_Motion* o) { assign(o); }
};
class CSDLIB_CResourceBase_CSDLIB_FontList {
public:
    virtual ~CSDLIB_CResourceBase_CSDLIB_FontList();
    virtual void assign(const CSDLIB_CResourceBase_CSDLIB_FontList* o);
    Sub sub;
    s32 wC;
    CSDLIB_CResourceBase_CSDLIB_FontList() { Sub& r = sub; initSub(r); wC = 0; }
};
class CSDLIB_CFontList : public CSDLIB_CResourceBase_CSDLIB_FontList {
public:
    CSDLIB_CFontList(const CSDLIB_CResourceBase_CSDLIB_FontList* o) { assign(o); }
};
struct S {
    char pad0[4];
    char f4[8];
    s32 wC;
    char pad10[0x84 - 0x10];
    CSDLIB_CResourceBase_CSDLIB_Motion* p84;
    CSDLIB_CResourceBase_CSDLIB_FontList* p88;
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
        d->p84->~CSDLIB_CResourceBase_CSDLIB_Motion();
        d->p84 = 0;
    }
    if (s->p84) d->p84 = new (d->pF4 + 0x20) CSDLIB_CMotion(s->p84);
    if (d->p88) {
        d->p88->~CSDLIB_CResourceBase_CSDLIB_FontList();
        d->p88 = 0;
    }
    if (s->p88) d->p88 = new (d->pF4) CSDLIB_CFontList(s->p88);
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
