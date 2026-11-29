#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
extern "C" f32 fabsf(f32);
extern "C" void func_00229910(void* p, V* a, V* b, V* c);
extern "C" void func_00238F00(void* s, V* v);
extern "C" void func_00238F60(void* s, V* v);
extern "C" V func_000ED2F0(const V& a, const V& b);
extern "C" f32 func_001F9300(const V& a, const V& b);
extern "C" void func_00229CA0(void* p, V* v, f32 f);
extern "C" f32 func_00238770(void* s, V* a, V* b, const V& p);
extern "C" void func_00229A20(void* p, f32 f);
extern "C" void func_002385B0(char* self, const V& p, s32 flag, f32 d) {
    if (fabsf(d) < 0.01f) d = d > 0.0f ? 0.01f : -0.01f;
    V a;
    V b;
    V c;
    func_00229910(*(char**)(self + 8), &a, &b, &c);
    func_00238F00(self, &b);
    func_00238F00(self, &c);
    func_00238F60(self, &a);
    f32 len = *(f32*)(*(char**)(self + 8) + 0x14);
    if (flag == 0) {
        bool neg = func_001F9300(func_000ED2F0(p, a), c) < 0.0f;
        if (neg) d *= -1.0f;
    }
    V e;
    func_00229CA0(*(char**)(self + 8), &e, len + d);
    func_00238F60(self, &e);
    f32 r = func_00238770(self, &a, &e, p);
    func_00229A20(*(char**)(self + 8), len + d * r);
}
