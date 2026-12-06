#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
class CVectorSq { public: virtual void v0() {} CVector* m; CVectorSq(f32 a, f32 b, f32 c); };
CVectorSq::CVectorSq(f32 a, f32 b, f32 c) { m = new CVector(a, b, c); }
