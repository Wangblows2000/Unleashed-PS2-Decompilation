#include "common.h"
struct M { f32 m[16]; };
struct A { char p[0x10]; M* f10; };
extern "C" f32 D_00870068;
extern "C" void func_001FA490(M* d, const M* s);
extern "C" void func_001F9F90(M* m, f32 f);
extern "C" s32 func_00398760(char* self, A* a) {
    M t;
    func_001FA490(&t, (M*)(self + 0x230));
    func_001F9F90(&t, D_00870068);
    func_001FA490(a->f10, &t);
    return 1;
}
