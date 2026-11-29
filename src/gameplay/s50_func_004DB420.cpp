#include "common.h"
struct F4 { f32 a, b, c, d; };
extern "C" F4* func_004DB4A0(void* p);
extern "C" void func_000D15C0(void* p);
class C_0084B430 { public: virtual void v0() {} C_0084B430() { func_000D15C0(this); } };
class C_0084A6A0 : public C_0084B430 { public: virtual void v0() {} };
extern "C" F4 func_004DB420(void* arg) {
    F4* v = func_004DB4A0(arg);
    if (v == 0) {
        C_0084A6A0 e;
    }
    return *v;
}
