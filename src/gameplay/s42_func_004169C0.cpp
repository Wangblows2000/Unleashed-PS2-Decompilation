#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
struct M40 { char pad[0x40]; };
extern "C" void func_001FA490(void* d, void* s);
extern "C" void func_001FA0B0(M40* m, CVector* v);
extern "C" void func_004169C0(void* d, char* a) {
    M40 m;
    func_001FA490(&m, a + 0xC0);
    {
        CVector v(0.0f, -*(f32*)(a + 0x224), 0.0f);
        func_001FA0B0(&m, &v);
    }
    func_001FA490(d, &m);
}
