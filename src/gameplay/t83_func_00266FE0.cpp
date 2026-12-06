#include "common.h"
class CVector {
public:
    f32 x, y, z;
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector() {}
};
struct V3 { f32 x, y, z; V3(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} };
struct Mtx { char b[0x40]; };
extern "C" Mtx D_007C2DE0;
extern "C" void* func_00164070(void);
extern "C" void func_001FA490(Mtx* d, const Mtx* s);
extern "C" void func_001F9FE0(Mtx* m, s32 ang);
extern "C" CVector func_001FA620(const Mtx* m, const CVector* v);
extern "C" CVector func_000DB420(CVector* d, const CVector* s);
extern "C" f32 func_000F6AF0(void* self);
extern "C" void func_000F6370(void* cam, V3* pos, V3* up, V3* z, f32 f);
struct S266FE0 { char pad[0x5C]; s32 ang; };
extern "C" void func_00266FE0(S266FE0* self) {
    void* cam = func_00164070();
    V3 pos(0.0f, 20.0f, 30.0f);
    V3 up(0.0f, 1.0f, 0.0f);
    self->ang += 300;
    Mtx m;
    func_001FA490(&m, &D_007C2DE0);
    func_001F9FE0(&m, self->ang);
    CVector v(0.0f, 1.0f, 0.0f);
    func_000DB420(&v, &func_001FA620(&m, &v));
    up.x = v.x;
    up.y = v.y;
    up.z = v.z;
    V3 zero(0.0f, 0.0f, 0.0f);
    func_000F6370(cam, &pos, &up, &zero, func_000F6AF0(self));
}
