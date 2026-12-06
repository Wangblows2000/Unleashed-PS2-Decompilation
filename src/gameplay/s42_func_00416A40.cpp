#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
struct M40 { char pad[0x40]; };
extern "C" f32 D_007F78AC[], D_007F78B0[];
extern "C" void func_001FA490(void* d, void* s);
extern "C" void func_001FA0B0(M40* m, CVector* v);
extern "C" void func_00416A40(void* d, char* a) {
    M40 m;
    func_001FA490(&m, a + 0xC0);
    {
        CVector v(0.0f, D_007F78AC[0], D_007F78B0[0]);
        func_001FA0B0(&m, &v);
    }
    func_001FA490(d, &m);
}
