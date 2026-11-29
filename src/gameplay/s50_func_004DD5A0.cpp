#include "common.h"
extern "C" void* func_000D6BD0(unsigned n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
struct F4 { f32 a, b, c, d; };
class C_0084ACF0 { public: virtual void v0() {} };
class C_0085CC50 : public C_0084ACF0 {
public:
    F4 f;
    C_0085CC50(const f32* p) : f(*(const F4*)(p + 1)) {}
    virtual void v0() {}
};
extern "C" C_0085CC50* func_004DD5A0(f32* p) {
    return new C_0085CC50(p);
}
