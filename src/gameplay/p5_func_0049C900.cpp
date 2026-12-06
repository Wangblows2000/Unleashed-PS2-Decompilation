#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector {
public:
    f32 x, y, z;
    CVector() { func_001F94C0(this); }
    CVector(void* src);
    virtual ~CVector() {}
    CVector& operator=(const CVector& o);
};
extern "C" CVector func_000DB420(void* d, const void* s);
extern "C" void func_00517E30(CVector* d, void* s);
inline CVector::CVector(void* src) { func_00517E30(this, src); }
inline CVector& CVector::operator=(const CVector& o) { func_000DB420(this, &o); return *this; }
extern "C" CVector func_0016DE60(void*);
extern "C" void func_001F92F0(CVector*, const CVector*);
extern "C" void func_001F94D0(CVector*, f32);
extern "C" void func_001F92E0(CVector*, const CVector*);
extern "C" void func_0049CC10(void*, s32, const CVector*);
struct Ent { u8 en; char pad[7]; f32 scale; char pad2[4]; };
extern "C" const Ent D_00801664[];
extern "C" CVector D_007C2DD0;
struct U { char pad[0x14C]; char m; };
struct S1 { U* u; };
struct S0 { S1* p; };
extern "C" S0* D_00872D68;
extern "C" void func_0049C900(void* self, s32 idx, f32 t) {
    if (D_00801664[idx].en) {
        CVector v;
        t *= D_00801664[idx].scale;
        v = func_0016DE60(self);
        if (t != 1.0f) {
            S1* p = D_00872D68->p;
            U* u = p ? p->u : 0;
            CVector c(&u->m);
            func_001F92F0(&v, &c);
            func_001F94D0(&v, t);
            func_001F92E0(&v, &c);
        }
        func_0049CC10(self, idx, &v);
    } else {
        func_0049CC10(self, idx, &D_007C2DD0);
    }
}
