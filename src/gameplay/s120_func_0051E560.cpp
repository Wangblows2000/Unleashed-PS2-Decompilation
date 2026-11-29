#include "common.h"
struct V { f32 x, y, z, w; };
struct M { f32 m[16]; };
extern f32* D_00873C90;
extern "C" void func_005182E0(M*, f32*);
extern "C" void func_00536480(M*, void*);
extern "C" void func_005362C0(V*, void*);
extern "C" void func_00536A60(void*, M*);
extern "C" void func_0051E560(void* a, void* b) {
    M m90;
    V v80;
    V v70;
    M m30;
    func_005182E0(&m90, D_00873C90);
    func_00536480(&m30, a);
    func_005362C0(&v80, &m30);
    func_005362C0(&v70, &m30.m[4]);
    f32* q = D_00873C90;
    m90.m[0] = q[0] * v80.x + q[4] * v70.x;
    m90.m[4] = q[0] * v80.y + q[4] * v70.y;
    m90.m[8] = q[0] * v80.z + q[4] * v70.z;
    m90.m[1] = q[1] * v80.x + q[5] * v70.x;
    m90.m[5] = q[1] * v80.y + q[5] * v70.y;
    m90.m[9] = q[1] * v80.z + q[5] * v70.z;
    func_00536A60(b, &m90);
}
