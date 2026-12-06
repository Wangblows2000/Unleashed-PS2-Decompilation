#include "common.h"
class CVector {
public:
    f32 x, y, z;
    virtual ~CVector() {}
};
extern "C" CVector func_000DB420(CVector* d, const CVector* s);
extern "C" CVector D_007C2DD0;
struct S20B720 {
    char pad0[0x60];
    CVector v60;
    CVector v70;
    s32 n80;
    char pad84[0xC];
    CVector v90;
    s32 nA0;
    char padA4[0xC];
    char pB0[4];
};
extern "C" void* func_00175BB0(S20B720* s);
extern "C" void func_00175AD0(S20B720* s);
extern "C" CVector func_00183250(void* o);
extern "C" void func_00183660(void* o);
extern "C" CVector func_00188FA0(void* o);
extern "C" CVector func_00189010(void* o);
extern "C" CVector func_0016F6D0(const CVector& v, f32 s);
extern "C" void func_00189070(void* o, const CVector& v);
extern "C" void func_0019CAA0(void* p);
extern "C" void func_001856D0(void* o, s32 n);
extern "C" void func_001E2520(void* o);
extern "C" void func_0020B720(S20B720* self) {
    void* o = func_00175BB0(self);
    func_00175AD0(self);
    func_000DB420(&self->v60, &func_00183250(o));
    func_00183660(o);
    func_000DB420(&self->v70, &func_00188FA0(o));
    func_00189070(o, func_0016F6D0(func_00189010(o), 1.0f));
    func_0019CAA0(self->pB0);
    func_001856D0(o, 0x4D);
    func_001E2520(o);
    self->n80 = 0;
    func_000DB420(&self->v90, &D_007C2DD0);
    self->nA0 = 0;
}
