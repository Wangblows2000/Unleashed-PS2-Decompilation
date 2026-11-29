#include "common.h"
struct M { f32 m[16]; };
struct G { char pad[0x30]; f32 scale; };
extern "C" G* D_00872F48;
extern "C" void func_001FA300(M* out, f32 a);
extern "C" void func_001FA500(M* out, void* a, M* b);
extern "C" void func_000D9530(void* p);
extern "C" void func_000D9CF0(M* m, void* p, s32 f, s32 g);
extern "C" void func_004CA0F0(char* self) {
    M t;
    M r;
    func_001FA300(&r, 2.09439516f * D_00872F48->scale);
    func_001FA500(&t, self + 0xC0, &r);
    func_000D9530(self + 0x1BC);
    func_000D9CF0(&t, self + 0x19C, 0x101, 0);
}
