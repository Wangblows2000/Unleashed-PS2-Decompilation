#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
extern "C" int func_001F2890(void*, void*, int, int, int);
extern "C" C_0084A2C0 func_000DB420(int, void*);
extern "C" int func_001F2790(void* s, int a, int b, int c, int d, int e) {
    struct P { C_0084A2C0 a; C_0084A2C0 b; char pad[0x10]; } p;
    if (func_001F2890(s, &p.a, c, d, e)) {
        func_000DB420(a, &p.b);
        func_000DB420(b, &p.a);
        return 1;
    }
    return 0;
}
