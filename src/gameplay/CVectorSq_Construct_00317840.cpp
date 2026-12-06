#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CVector { public: f32 x, y, z; CVector(f32* a) : x(a[0]), y(a[1]), z(1.0f) {} virtual ~CVector() {} };
class CVectorSq { public: virtual void v0() {} CVector* m; CVectorSq(f32* a); };
CVectorSq::CVectorSq(f32* a) { m = new CVector(a); }
