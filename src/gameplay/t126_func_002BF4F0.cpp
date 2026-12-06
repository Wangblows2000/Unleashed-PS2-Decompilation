#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 { public: f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
struct M { f32 m[16]; };
struct Q { f32 x, y, z, w; };
struct F3 { f32 x, y, z; };
struct R { f32 v[6]; };
class UnkVirt_002BF4F0 { public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual void v7(f32 a, void* b, R* c); };
extern "C" char* D_008730C4;
extern "C" char* func_00214F20(void* o);
extern "C" void func_005F4430(char* o);
extern "C" V func_00214E20(void* o);
extern "C" V func_000DB420(void* d, const V& s);
extern "C" Q func_00214EA0(void* o);
extern "C" void Vec3_Normalize(V* v);
extern "C" void func_001F8A30(M* m, void* q);
extern "C" V func_002BEEC0(char* s, M* m, int a);
extern "C" f32 func_001F96E0(V* a, V* b);
extern "C" V func_000ED2F0(void* a, void* b);
extern "C" f32 func_001F93A0(V* v);
extern "C" void* func_00201C00(void* o);
extern "C" s32 func_0010BB70(void* p);
extern "C" f32 func_002BF4F0(f32 dt, char* self, f32* tgt, void* unused, void* obj) {
    char* o = func_00214F20(obj);
    func_005F4430(o);
    R r;
    (*(UnkVirt_002BF4F0**)(o + 0x10))->v7(0.0f, o + 0xE0, &r);
    *(f32*)(self + 0x170) = r.v[5];
    *(f32*)(self + 0x174) = r.v[1];
    func_000DB420(self + 0x130, func_00214E20(obj));
    *(Q*)(self + 0x140) = func_00214EA0(obj);
    f32 best = 1.0f;
    V d(*(f32*)(self + 0x130) - tgt[0], 0.0f, *(f32*)(self + 0x138) - tgt[2]);
    Vec3_Normalize(&d);
    V cur;
    M m;
    func_001F8A30(&m, self + 0x140);
    for (int i = 0; i < 4; i++) {
        func_000DB420(&cur, func_002BEEC0(self, &m, i << 14));
        f32 dot = func_001F96E0(&cur, &d);
        if (dot < best) {
            best = dot;
            func_000DB420(self + 0x160, cur);
            *(s32*)(self + 0x178) = i << 14;
        }
    }
    F3 t;
    t.x = *(f32*)(self + 0x130);
    t.z = *(f32*)(self + 0x138);
    t.y = tgt[1] + dt * *(f32*)(D_008730C4 + 0x12E4);
    *(F3*)(self + 0x150) = t;
    f32 lo = 0.399999976f + *(f32*)(self + 0x174);
    if (*(f32*)(self + 0x154) < lo) {
        *(f32*)(self + 0x154) = lo;
    } else {
        f32 hi = -1.19999993f + *(f32*)(self + 0x170);
        if (*(f32*)(self + 0x154) > hi) *(f32*)(self + 0x154) = hi;
    }
    *(f32*)(self + 0x150) = *(f32*)(self + 0x130) + 0.399999976f * *(f32*)(self + 0x160);
    *(f32*)(self + 0x158) = *(f32*)(self + 0x138) + 0.399999976f * *(f32*)(self + 0x168);
    V diff = func_000ED2F0(self + 0x150, tgt);
    *(f32*)(self + 0x180) = func_001F93A0(&diff);
    *(s32*)(self + 0x17C) = *(s32*)(self + 0x178);
    *(s32*)(self + 0x118) = func_0010BB70(func_00201C00(obj));
    return *(f32*)(self + 0x180);
}
