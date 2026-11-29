#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
extern char* D_00872F48;
extern int D_00872FAC;
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0&, const C_0084A2C0&);
extern "C" C_0084A2C0 func_0016F6D0(void*, f32);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0&, const C_0084A2C0&);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0&, const C_0084A2C0&);
extern "C" void* func_001ECFA0(void*);
extern "C" int func_001F2790(void*, C_0084A2C0*, C_0084A2C0*, C_0084A2C0*, C_0084A2C0*, int);
extern "C" f32 func_001F93A0(const C_0084A2C0&);
extern "C" int func_003ED9E0(char* t, C_0084A2C0& arg) {
    C_0084A2C0 f0, e0, d0, c0;
    func_000DB420(d0, *(C_0084A2C0*)(D_00872F48 + 0xF0));
    func_000DB420(c0, func_000ED300(d0, func_0016F6D0(t, 5.0f)));
    if (func_001F2790(func_001ECFA0(D_00872F48), &f0, &e0, &d0, &c0, D_00872FAC)) {
        C_0084A2C0 b0 = func_000ED2F0(f0, d0);
        if (func_001F93A0(b0) < 1.0f) {
            func_000DB420(arg, func_000ED2F0(f0, func_000ED300(d0, func_0016F6D0(t, 1.0f))));
            return 1;
        }
    }
    return 0;
}
