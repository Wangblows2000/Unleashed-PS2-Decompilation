#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
struct M { char b[64]; } __attribute__((aligned(16)));
extern "C" f32 D_007F78A8[];
extern "C" f32 D_00870068;
extern "C" void func_001FA490(void*, void*);
extern "C" void func_001FA0B0(void*, void*);
extern "C" void func_001F9F90(void*, f32);
static inline void h1(char* self, M* out) {
    M b;
    func_001FA490(&b, self + 0xC0);
    {
        CVector v(0.0f, -*(f32*)(self + 0x224), 0.0f);
        func_001FA0B0(&b, &v);
    }
    func_001FA490(out, &b);
}
extern "C" int func_00416E70(char* self, char* p) {
    M c;
    M b2;
    h1(self, &b2);
    {
        CVector v2(0.0f, D_007F78A8[0], 0.0f);
        func_001FA0B0(&b2, &v2);
    }
    func_001FA490(&c, &b2);
    func_001F9F90(&c, D_00870068);
    func_001FA490(*(void**)(p + 0x10), &c);
    return 1;
}
