#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
extern "C" char D_007F50F8[];
extern "C" int func_0024C580(void*, void*, char*);
extern "C" void func_001FA0A0(void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0&, const C_0084A2C0&);
extern "C" void func_001F9D70(void*, const C_0084A2C0&);
extern "C" void func_003EB3D0(void* a, void* d, void* k) {
    char buf[0x40];
    if (func_0024C580(k, buf, D_007F50F8)) {
        func_001FA0A0(d);
        C_0084A2C0 t = func_001F9D00(buf);
        C_0084A2C0 v(0.0f, 0.5f, 0.0f);
        C_0084A2C0 r = func_000ED300(t, v);
        func_001F9D70(d, r);
    }
}
