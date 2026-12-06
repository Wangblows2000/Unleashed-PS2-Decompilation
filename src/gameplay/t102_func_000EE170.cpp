#include "common.h"
// Picks the first of three slots whose id is not already present in the 0x30-stride table; stores it in D_00872CF0 (TENTATIVE).
struct CD_000DB3D0 { char pad[0xC]; CD_000DB3D0(); ~CD_000DB3D0(); };
struct T102K { int id; char pad[0x2C]; };
struct T102E { int a; int b; char pad[0x2C]; };
struct T102S { char pad[0x1A8]; T102K k[3]; char pad2[0x5B0 - 0x238]; char m5B0[0x728 - 0x5B0]; T102E e[3]; };
extern "C" char D_0087F7B0[];
extern int D_00872CF0;
extern "C" int func_000EB880(void* p);
extern "C" f32 func_000E73C0(int a);
extern "C" void* func_000E77B0();
extern "C" void* func_000EE320(void* p);
extern "C" CD_000DB3D0 CVector_Construct(void* p);
extern "C" int func_00116020(void* m, int a, const CD_000DB3D0* t, f32 f);
extern "C" int func_000EE170(T102S* self) {
    if (func_000EB880(D_0087F7B0)) return 0;
    int flag = 0;
    if (self->e[0].a >= 0 && self->e[1].a >= 0 && self->e[2].a >= 0 && self->e[0].b != self->e[1].b &&
        self->e[1].b != self->e[2].b && self->e[2].b != self->e[0].b)
        flag = 1;
    for (int i = 0; i < 3; i++) {
        if (self->e[i].a < 0) continue;
        if (flag) {
            f32 t = func_000E73C0(self->e[i].a);
            if (!func_00116020(self->m5B0, self->e[i].a, &CVector_Construct(func_000EE320(func_000E77B0())), t)) continue;
        }
        int j;
        for (j = 0; j < 3; j++) {
            if (self->k[j].id == self->e[i].b) break;
        }
        if (j >= 3) {
            D_00872CF0 = self->e[i].b;
            return 1;
        }
    }
    return 0;
}
