#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct Q { f32 x, y, z, w; };
extern "C" void func_001F8A30(void*, const Q*);
struct M { f32 m[16]; M(const Q& q) { func_001F8A30(this, &q); } };
extern "C" void* func_002D6230(void*);
extern "C" void func_0018FD30(void*, C_0084A2C0*, C_0084A2C0*);
extern "C" Q func_001F8BE0(const C_0084A2C0*, const C_0084A2C0*);
extern "C" void func_001F9D70(M*, C_0084A2C0*);
extern "C" void func_001FA090(M*, f32, f32, f32);
extern "C" void func_002AF3C0(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_002AF780(void*, s32, M*, s32, s32);
extern char D_002AF400[];
extern char D_00891260[];
extern char D_0087C600[];
extern void* D_00873234;
extern s8 D_00872CEC;
inline void* inst() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, D_002AF400, D_00891260);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
struct Obj { char pad[0x20]; void* f20; };
extern "C" void func_003CE7E0(Obj* o) {
    void* e = func_002D6230(o->f20);
    C_0084A2C0 a;
    C_0084A2C0 b;
    func_0018FD30(e, &a, &b);
    C_0084A2C0 up(0.0f, 1.0f, 0.0f);
    M m(func_001F8BE0(&up, &b));
    func_001F9D70(&m, &a);
    func_001FA090(&m, 0.5f, 0.5f, 0.5f);
    func_002AF780(inst(), 14, &m, 0, 1);
}
