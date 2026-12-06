#include "common.h"
struct V { f32 x, y, z, w; };
struct M { f32 m[16]; };
extern "C" void func_005182D0(V* d, M* m);
extern "C" void func_00518310(M* d, M* m);
extern "C" void func_00518230(V* d, M* m, V* s);
extern "C" void func_00529970(M* m, V* v);
extern "C" void func_00518850(M* d, M* s, f32 x, f32 y, f32 z);
extern "C" void Matrix4_Multiply(M* d, M* a, M* b);
extern "C" void func_00520C30(M* m);
extern "C" void func_00518AB0(M* d, M* s);
extern "C" void func_00518910(M* m, V* v);
extern "C" void func_005294F0(M* m, M* v, M* n, f32 k) {
    V t0;
    M t1;
    M t2;
    func_005182D0(&t0, n);
    func_00518310(&t1, m);
    func_00518230(&t0, &t1, &t0);
    func_00529970(m, &t0);
    f32 sx = v->m[0];
    func_00518850(v, v, 1.0f / sx, 1.0f, 1.0f);
    Matrix4_Multiply(m, m, v);
    func_00520C30(&t2);
    func_00518AB0(&t2, n);
    func_00518AB0(n, m);
    t0.x = k * sx;
    t0.y = 0.0f;
    t0.z = 0.0f;
    t0.w = 1.0f;
    func_00518230(&t0, m, &t0);
    func_00518910(n, &t0);
    Matrix4_Multiply(n, n, &t2);
    func_00518850(m, m, sx, 1.0f, 1.0f);
    func_00518850(n, n, sx, 1.0f, 1.0f);
}
