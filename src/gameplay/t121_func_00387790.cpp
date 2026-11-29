#include "common.h"
class C_0084A2C0 { public: f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {} };
extern "C" void func_001FA490(void*, const void*);
struct M { f32 m[16];
    M() {}
    M(const M& o) { func_001FA490(this, &o); }
    M& operator=(const M& o) { func_001FA490(this, &o); return *this; } };
struct Q { f32 x, y, z, w; };
extern "C" f32 fabsf(f32);
extern "C" {
extern void* D_00873234;
extern s8 D_00872CEC;
extern u8 D_0087C600[];
extern u8 D_00890D10[];
extern const M D_007C2DE0;
void func_002AF3C0(void* p);
void func_002AF400(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void func_002AFA30(void*, s32, M*);
char* func_002D6230(s32);
M func_001EF2E0(s32);
C_0084A2C0 func_0016E680(char*);
C_0084A2C0 func_001F93C0(const C_0084A2C0&);
C_0084A2C0 func_00183250(char*);
f32 func_001F9300(const C_0084A2C0*, const C_0084A2C0&);
C_0084A2C0 func_001F9CF0(const M&);
Q func_001F8B20(const C_0084A2C0&, f32);
M func_001F8A30(const Q&);
C_0084A2C0 func_001FA620(const M&, const C_0084A2C0&);
M func_001FA500(const M&, const M&);
C_0084A2C0 func_0016DE60(char*);
C_0084A2C0 func_000ED300(const C_0084A2C0&, const C_0084A2C0&);
void func_001F9D70(M*, const C_0084A2C0&);
void func_001FA090(M*, f32, f32, f32);
}
static inline void* Mgr() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, (void*)func_002AF400, D_00890D10);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
static inline f32 lerp(f32 a, f32 b, f32 t) { return a + t * (b - a); }
static inline M mk(bool f, const M& m) {
    if (f) return func_001F8A30(func_001F8B20(func_001F9CF0(m), 3.141592f));
    return D_007C2DE0;
}
extern "C" void func_00387790(char* s) {
    if (*(s32*)(s + 0x28) == -1) return;
    char* o = func_002D6230(*(s32*)(s + 0x20));
    M m = func_001EF2E0(*(s32*)(o + 0xD0));
    bool flag = false;
    C_0084A2C0 n = func_001F93C0(func_0016E680(o));
    C_0084A2C0 b = func_00183250(o);
    f32 d = func_001F9300(&n, b);
    if (d >= 0.0f) flag = true;
    f32 ad = fabsf(d);
    f32 c = (7.0f < ad) ? 7.0f : ad;
    f32 c2 = (0.0f > c) ? 0.0f : c;
    f32 sc = lerp(0.0f, 1.0f, c2 / 7.0f);
    M r;
    if (flag) r = func_001F8A30(func_001F8B20(func_001F9CF0(m), 3.141592f));
    else r = D_007C2DE0;
    C_0084A2C0 w = func_001FA620(m, C_0084A2C0(0.0f, 0.1f, 0.0f));
    m = func_001FA500(r, m);
    func_001F9D70(&m, func_000ED300(func_0016DE60(o), w));
    func_001FA090(&m, sc, sc, sc);
    func_002AFA30(Mgr(), *(s32*)(s + 0x28), &m);
}
