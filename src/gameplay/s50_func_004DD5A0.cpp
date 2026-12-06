#include "common.h"
extern "C" void* func_000D6BD0(unsigned n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
struct F4 { f32 a, b, c, d; };
class boost_any_placeholder { public: virtual void v0() {} };
class boost_any_holder_CNutsDarkGaiaEye_stcDGShakeCam : public boost_any_placeholder {
public:
    F4 f;
    boost_any_holder_CNutsDarkGaiaEye_stcDGShakeCam(const f32* p) : f(*(const F4*)(p + 1)) {}
    virtual void v0() {}
};
extern "C" boost_any_holder_CNutsDarkGaiaEye_stcDGShakeCam* func_004DD5A0(f32* p) {
    return new boost_any_holder_CNutsDarkGaiaEye_stcDGShakeCam(p);
}
