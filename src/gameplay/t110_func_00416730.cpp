#include "common.h"
class Cnt { public: long use; long weak; virtual void v0(); virtual void v1(); virtual void v2(); };
struct SC {
  Cnt* c;
  SC() {}
  SC(const SC& o) : c(o.c) { if (c) c->use++; }
  ~SC() { Cnt* x = c; if (x) { if (--x->use == 0) { x->v1(); if (--x->weak == 0) x->v2(); } } }
};
struct SP {
  void* p; SC sc;
  SP() {}
  SP(const SP& o) : p(o.p), sc(o.sc) {}
};
class CVector {
public:
    f32 x, y, z;
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector(void* p);
    virtual ~CVector() {}
};
struct M44 { f32 m[16]; };
struct Q { f32 q[4]; };
extern "C" void func_0010BD30(void*, const void*, int, int, f32, SP);
extern "C" int func_001ED750(void*, int, int);
extern "C" void* D_00872F48;
extern f32 D_008708C0;
extern f32 D_008708C4;
extern "C" char D_007F78C0[];
extern "C" char D_007F78D8[];
extern "C" char D_007F78E0[];
extern "C" char D_007F78E8[];
extern "C" char D_007F78F0[];
extern "C" void func_00517E30(CVector*, void*);
inline CVector::CVector(void* p) { func_00517E30(this, p); }
extern "C" M44 func_001FA270(f32);
extern "C" Q func_00516E40(void*);
extern "C" M44 func_001FA1B0(const Q&);
extern "C" M44 func_001FA500(const M44&, const M44&);
extern "C" CVector func_001DA790(const M44&, const CVector&);
extern "C" CVector func_0016F6D0(const CVector&, f32);
extern "C" SP Message_MsgSpringImpulse_MakeSharedPtr4(const CVector&, const CVector&, const char*, const char*, const char*, const char*, const char*);
static inline M44 rot(f32 k) { return func_001FA270(k); }
extern "C" void GimSonicReel_SendSpringImpulse(char* t) {
    int s0 = func_001ED750(D_00872F48, 0, 0);
    CVector a(t + 0x17C);
    CVector b = func_0016F6D0(func_001DA790(func_001FA500(func_001FA1B0(func_00516E40(t + 0x188)), rot(1.2217305f)), CVector(0.0f, 0.0f, -1.0f)), 18.6f);
    func_0010BD30(t + 0x20, D_007F78C0, 0x1C1, s0, 0.0f, SP((const SP&)Message_MsgSpringImpulse_MakeSharedPtr4(a, b, D_007F78D8, D_007F78E0, D_007F78E8, D_007F78E8, D_007F78F0)));
}
/* GimSonicReel_SendSpringImpulse was func_00416730 (address 0x00416730); evidence: analysis/naming/names.csv */
