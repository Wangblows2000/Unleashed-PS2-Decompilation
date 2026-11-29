#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct M { char b[64]; } __attribute__((aligned(16)));
struct Ent { f32 f[5]; };
extern "C" Ent D_007F75C0[];
extern "C" void func_001FA490(void*, void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_001F9D70(void*, void*);
extern "C" void func_001FA300(void*, f32);
extern "C" void func_001FA500(void*, void*, void*);
extern "C" f32 D_00870068;
extern "C" int func_00414C10(char* self, char* p) {
    M e, d, c, a;
    func_001FA490(&a, self + 0x240);
    {
    C_0084A2C0 t = func_001F9D00(self + 0x240);
    t.y += D_007F75C0[*(int*)(self + 0x1A0)].f[0];
    func_001F9D70(&a, &t);
    func_001FA490(&e, &a);
    }
    if (*(f32*)(self + 0x28C) > 0.0f) {
        func_001FA490(*(void**)(p + 0x10), &e);
    } else {
        func_001FA300(&c, D_00870068);
        func_001FA500(&d, &e, &c);
        func_001FA490(*(void**)(p + 0x10), &d);
    }
    return 1;
}
