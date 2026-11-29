#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct M40 { char pad[0x40]; };
extern "C" f32 D_007F78A8[];
extern "C" void func_001FA490(void* d, void* s);
extern "C" void func_001FA0B0(M40* m, C_0084A2C0* v);
extern "C" void func_004169C0(M40* m, void* a);
extern "C" void func_00416950(void* d, void* a) {
    M40 m;
    func_004169C0(&m, a);
    {
        C_0084A2C0 v(0.0f, D_007F78A8[0], 0.0f);
        func_001FA0B0(&m, &v);
    }
    func_001FA490(d, &m);
}
