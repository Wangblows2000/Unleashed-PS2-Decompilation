#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
extern "C" char D_007F50F8[];
extern "C" int func_0024C580(void*, void*, char*);
extern "C" void func_001FA0A0(void*);
extern "C" CVector func_001F9D00(void*);
extern "C" CVector func_000ED300(const CVector&, const CVector&);
extern "C" void func_001F9D70(void*, const CVector&);
extern "C" void func_003EB3D0(void* a, void* d, void* k) {
    char buf[0x40];
    if (func_0024C580(k, buf, D_007F50F8)) {
        func_001FA0A0(d);
        CVector t = func_001F9D00(buf);
        CVector v(0.0f, 0.5f, 0.0f);
        CVector r = func_000ED300(t, v);
        func_001F9D70(d, r);
    }
}
