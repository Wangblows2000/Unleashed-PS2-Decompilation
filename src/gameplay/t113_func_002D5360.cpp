#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
struct Q { f32 q[4]; };
struct M;
extern "C" void func_001FA490(M* d, const M* s);
struct M { f32 m[16]; M(const M& o); M& operator=(const M& o) { func_001FA490(this, &o); return *this; } };
struct R { u8 pad[0xD0]; void* pD0; u8 padD4[0x114 - 0xD4]; u32 x114; };
struct S { u8 pad[0x20]; s32 x20; u8 pad24[4]; s32 x28; };
extern "C" char D_0087C600[];
extern "C" char D_00885AE0[];
extern "C" void* D_00873234;
extern "C" s8 D_00872CEC;
extern f32 D_00873278;
extern f32 D_00870108;
extern "C" {
void func_002AF3C0(void*);
void func_002AF400();
void func_00539F80(void*, void (*)(), void*);
R* func_002D6230(s32 a);
M func_001EF2E0(void* p);
V func_001F9CF0(const M* m);
Q func_001F8B20(const V* v, f32 a);
M func_001F8A30(const Q* q);
s32 func_00167510(u32 a, u32* out, f32* scale, s32 id);
f32 func_00167660(u32 a);
V func_001FA620(const M* m, const V* v);
M func_001FA500(const M* a, const M* b);
V func_0016DE60(R* r);
V func_000ED300(const V* a, const V* b);
void func_001F9D70(M* m, const V* v);
void func_002AFA30(void* p, s32 h, M* m);
}
static inline void* inst() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_00885AE0);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
static inline f32 get_limit(R* r, s32 id) {
    u32 h;
    f32 scale;
    if (func_00167510(r->x114, &h, &scale, id)) {
        return scale * func_00167660(h);
    }
    return D_00873278;
}
extern "C" void func_002D5360(S* self) {
    if (self->x28 == -1) return;
    R* r = func_002D6230(self->x20);
    M m = func_001EF2E0(r->pD0);
    M e = func_001F8A30(&func_001F8B20(&func_001F9CF0(&m), D_00870108));
    V d = func_001FA620(&m, &V(get_limit(r, 0x11D), get_limit(r, 0x11E), get_limit(r, 0x11F)));
    m = func_001FA500(&e, &m);
    func_001F9D70(&m, &func_000ED300(&func_0016DE60(r), &d));
    func_002AFA30(inst(), self->x28, &m);
}
