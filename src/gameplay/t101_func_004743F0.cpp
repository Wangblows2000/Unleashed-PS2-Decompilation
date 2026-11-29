#include "common.h"
extern "C" void func_001FA490(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
struct Q { f32 x, y, z, w; };
struct M { f32 m[16]; M() {} M& operator=(const M& o) { func_001FA490(this, &o); return *this; } };
struct Ent { s32 type; s32 f4; s32 pad[7]; };
struct T { char p[0x668]; s32 f668[4]; };
extern "C" Q D_007C2DC0;
extern "C" M D_007C2DE0;
extern "C" Ent D_00766390[];
extern "C" Q func_001F8AC0(const C_0084A2C0&, s32);
extern "C" void func_00474640(T*, s32, M*);
extern "C" void func_001F9E80(M*, Q*);
extern "C" void func_0023B040(T*, s32, M*);
extern "C" void func_004743F0(T* self) {
    M m;
    Q q = D_007C2DC0;
    for (u32 i = 0; i < 3; i++) {
        m = D_007C2DE0;
        q = D_007C2DC0;
        Ent* e = &D_00766390[i];
        switch (e->type) {
        case 0:
            q = D_007C2DC0;
            break;
        case 1:
        case 2:
            q = func_001F8AC0(C_0084A2C0(1.0f, 0.0f, 0.0f), 0x3FFF);
            break;
        }
        func_00474640(self, e->f4, &m);
        func_001F9E80(&m, &q);
        func_0023B040(self, self->f668[e->type], &m);
    }
}
