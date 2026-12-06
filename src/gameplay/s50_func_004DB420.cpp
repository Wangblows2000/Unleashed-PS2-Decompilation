#include "common.h"
struct F4 { f32 a, b, c, d; };
extern "C" F4* func_004DB4A0(void* p);
extern "C" void func_000D15C0(void* p);
class boost_bad_any_cast { public: virtual void v0() {} boost_bad_any_cast() { func_000D15C0(this); } };
class std_exception : public boost_bad_any_cast { public: virtual void v0() {} };
extern "C" F4 func_004DB420(void* arg) {
    F4* v = func_004DB4A0(arg);
    if (v == 0) {
        std_exception e;
    }
    return *v;
}
