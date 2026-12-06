#include "common.h"
struct V3 { f32 x, y, z; };
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct Mtx { f32 m[16]; };
struct Obj { void* h; char pad[0x1C]; char sub[1]; };
extern "C" void func_001EF3E0(void* h);
extern "C" void func_001EF3D0(void* h, Mtx* m);
extern "C" s32 func_000DBC80(void* a, s32 k);
extern "C" s32 func_000DBC90(void* a, s32 b, Mtx* out, const Mtx* m);
extern "C" void func_005182C0(V3* out, const Mtx* m);
extern "C" C_0084A2C0 func_0029F1A0(Obj* o, s32 k) {
    func_001EF3E0(o->h);
    V3 v;
    Mtx w;
    Mtx m;
    func_001EF3D0(o->h, &m);
    if (func_000DBC90(o->sub, func_000DBC80(o->sub, k), &w, &m)) {
        func_005182C0(&v, &w);
        return C_0084A2C0(v.x, v.y, v.z);
    }
    return C_0084A2C0(0.0f, 0.0f, 0.0f);
}
